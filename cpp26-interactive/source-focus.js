(() => {
  'use strict';

  const rawStart = /(?:u8|u|U|L)?R"([^()\s\\]{0,16})\(/y;
  const quoteStart = /(?:u8|u|U|L)?(["'])/y;
  const identifier = /[\p{ID_Start}_$][\p{ID_Continue}$]*/yu;
  const ppNumber = /(?:\d|\.\d)(?:[eEpP][+-]|[\p{ID_Continue}.$]|'[\p{ID_Continue}$])*/yu;
  const punctuator = /%:%:|<=>|>>=|<<=|->\*|\.\.\.|##|::|\.\*|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|\/=|%=|&=|\|=|\^=|<:|:>|<%|%>|%:/y;

  function readAt(pattern, source, index) {
    pattern.lastIndex = index;
    return pattern.exec(source);
  }

  function tokenize(source, detectComments = true) {
    const tokens = [];
    let index = 0;
    while (index < source.length) {
      if (/\s/.test(source[index])) {
        index++;
        continue;
      }
      const start = index;
      let kind = 'code', open = false, closing = '';
      const raw = readAt(rawStart, source, index);
      const quote = readAt(quoteStart, source, index);
      if (detectComments && source.startsWith('//', index)) {
        kind = 'comment';
        let end = source.indexOf('\n', index + 2);
        while (end >= 0 && (source[end - 1] === '\\' || source.slice(end - 2, end) === '\\\r')) {
          end = source.indexOf('\n', end + 1);
        }
        index = end < 0 ? source.length : end;
      } else if (detectComments && source.startsWith('/*', index)) {
        kind = 'comment';
        const end = source.indexOf('*/', index + 2);
        index = end < 0 ? source.length : end + 2;
      } else if (raw) {
        kind = 'raw';
        closing = ')' + raw[1] + '"';
        const end = source.indexOf(closing, index + raw[0].length);
        open = end < 0;
        index = open ? source.length : end + closing.length;
      } else if (quote) {
        kind = 'literal';
        open = true;
        index += quote[0].length;
        while (index < source.length && source[index] !== '\n' && source[index] !== '\r') {
          if (source[index] === '\\') {
            index = Math.min(source.length, index + (source.slice(index + 1, index + 3) === '\r\n' ? 3 : 2));
          } else if (source[index++] === quote[1]) {
            open = false;
            break;
          }
        }
      } else {
        const token = readAt(ppNumber, source, index) ?? readAt(identifier, source, index) ?? readAt(punctuator, source, index);
        index += token ? token[0].length : 1;
      }
      if ((kind === 'literal' || kind === 'raw') && !open) {
        // 用户定义字面量的后缀属于同一个 token。
        index += readAt(identifier, source, index)?.[0].length ?? 0;
      }
      tokens.push({ kind, start, end:index, text:source.slice(start, index), open, closing });
    }
    return tokens;
  }

  function maskComments(source) {
    const output = source.split('');
    for (const token of tokenize(source)) {
      if (token.kind !== 'comment') continue;
      for (let index = token.start; index < token.end; index++) {
        if (source[index] !== '\n' && source[index] !== '\r') output[index] = ' ';
      }
    }
    return output.join('');
  }

  function findMatches(tokens, pattern, highlight) {
    if (!pattern.length) return;
    for (let index = 0; index <= tokens.length - pattern.length; index++) {
      const matches = pattern.every((part, offset) => {
        const token = tokens[index + offset];
        return token.kind === part.kind && (token.text === part.text
          || (part.open && offset === pattern.length - 1 && token.text.startsWith(part.text)));
      });
      if (matches) {
        const last = tokens[index + pattern.length - 1];
        highlight(tokens[index].start, last.start + pattern.at(-1).text.length);
      }
    }
  }

  function focusLines(source, fragments, { includeComments = false } = {}) {
    const tokens = tokenize(source), code = tokens.filter(token => token.kind !== 'comment');
    const comments = includeComments ? tokens.filter(token => token.kind === 'comment') : [];
    const lines = new Set();
    const lineAt = index => source.slice(0, index).split('\n').length;
    const highlight = (start, end) => {
      const lastLine = lineAt(end - 1);
      for (let line = lineAt(start); line <= lastLine; line++) lines.add(line);
    };

    for (const fragment of fragments) {
      const pattern = tokenize(fragment);
      if (!pattern.some(token => token.kind === 'comment')) findMatches(code, pattern, highlight);

      // 课程可以只引用原始字符串的最后一行，用右定界符表明意图。
      const tail = fragment.trim();
      const closing = tail.match(/\)[^()\s\\]{0,16}"$/)?.[0];
      if (closing) {
        for (const token of code) {
          if (token.kind === 'raw' && !token.open && token.closing === closing && token.text.endsWith(tail)) {
            highlight(token.end - tail.length, token.end);
          }
        }
      }

      if (comments.length) {
        const commentPattern = tokenize(fragment, false);
        for (const comment of comments) {
          findMatches(tokenize(comment.text, false), commentPattern,
            (start, end) => highlight(comment.start + start, comment.start + end));
        }
      }
    }
    return [...lines].sort((a, b) => a - b);
  }
  globalThis.CppSource = { maskComments, focusLines };
})();
