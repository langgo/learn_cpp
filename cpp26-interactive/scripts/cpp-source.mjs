// 这里只做保守的词法检查；完整 C++ 语义仍由编译和运行验证。
export function cppTokens(source) {
  const tokens = [];
  let index = 0;
  const operators = /^(%:%:|<=>|>>=|<<=|->\*|\.\.\.|##|::|\.\*|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|\/=|%=|&=|\|=|\^=|<:|:>|<%|%>|%:)/;
  while (index < source.length) {
    if (/\s/.test(source[index])) { index++; continue; }
    if (source.startsWith('//', index)) {
      let end = source.indexOf('\n', index + 2);
      while (end >= 0 && (source[end - 1] === '\\' || source[end - 1] === '\r' && source[end - 2] === '\\')) end = source.indexOf('\n', end + 1);
      index = end < 0 ? source.length : end; continue;
    }
    if (source.startsWith('/*', index)) {
      const end = source.indexOf('*/', index + 2);
      index = end < 0 ? source.length : end + 2; continue;
    }
    const start = index, rest = source.slice(index);
    const raw = rest.match(/^(?:u8|u|U|L)?R"([^()\s\\]{0,16})\(/);
    const literal = rest.match(/^(?:u8|u|U|L)?(["'])/);
    if (raw) {
      const end = source.indexOf(`)${raw[1]}"`, index + raw[0].length);
      index = end < 0 ? source.length : end + raw[1].length + 2;
    } else if (literal) {
      index += literal[0].length;
      while (index < source.length) {
        if (source[index] === '\\') index += 2;
        else if (source[index++] === literal[1]) break;
      }
    } else if (/^(?:\d|\.\d)/.test(rest)) {
      index++;
      while (index < source.length) {
        if (/[\w.']/u.test(source[index])) index++;
        else if (/[+-]/.test(source[index]) && /[eEpP]/.test(source[index - 1])) index++;
        else break;
      }
    } else {
      const name = rest.match(/^[\p{L}_$][\p{L}\p{N}_$]*/u);
      const operator = rest.match(operators);
      index += name ? name[0].length : operator ? operator[0].length : 1;
    }
    tokens.push({ text: source.slice(start, index), start, end: index });
  }
  return tokens;
}

export function hasMainDefinition(source) {
  const tokens = cppTokens(source).map(token => token.text);
  let scope = 0;
  for (let index = 0; index < tokens.length - 3; index++) {
    if (tokens[index] === '{') scope++;
    if (tokens[index] === '}') scope--;
    if (scope !== 0 || tokens[index] !== 'int' || tokens[index + 1] !== 'main' || tokens[index + 2] !== '(') continue;
    let depth = 1, next = index + 3;
    for (; next < tokens.length && depth; next++) {
      if (tokens[next] === '(') depth++;
      if (tokens[next] === ')') depth--;
    }
    if (tokens[next] === 'noexcept') next++;
    if (depth === 0 && tokens[next] === '{') return true;
  }
  return false;
}

function macroDefinitions(source) {
  // 换行续接属于预处理指令的一部分，不能当作新的指令。
  const logical = source.replace(/\\\r?\n/g, '');
  const lines = new Map();
  let line = 0, previous = 0;
  for (const token of cppTokens(logical)) {
    line += (logical.slice(previous, token.start).match(/\n/g) ?? []).length;
    previous = token.start;
    if (!lines.has(line)) lines.set(line, []);
    lines.get(line).push(token);
  }
  return [...lines.values()].filter(tokens => ['#','%:'].includes(tokens[0]?.text) && tokens[1]?.text === 'define' && /^[\p{L}_][\p{L}\p{N}_]*$/u.test(tokens[2]?.text ?? ''))
    .map(tokens => ({name:tokens[2].text, functionLike:tokens[3]?.text === '(' && tokens[3].start === tokens[2].end, tokens:tokens.slice(3).map(token => token.text)}));
}

export function whitespaceSensitiveMacros(source, configured = []) {
  const definitions = macroDefinitions(source);
  const names = new Set(configured);
  for (const definition of definitions) {
    if (definition.tokens.some(token => token === '#' || token === '%:')) names.add(definition.name);
  }
  // 包装字符串化宏和对象宏别名也必须保留实参中的空白。
  let changed;
  do {
    changed = false;
    for (const definition of definitions) {
      if (!names.has(definition.name) && definition.tokens.some(token => names.has(token))) {
        names.add(definition.name); changed = true;
      }
    }
  } while (changed);
  return [...names].sort();
}

export function cppMeaning(source, configured = []) {
  const tokens = cppTokens(source);
  const sensitive = new Set(whitespaceSensitiveMacros(source, configured)), calls = [];
  for (let index = 0; index < tokens.length - 1; index++) {
    if (!sensitive.has(tokens[index].text) || tokens[index + 1].text !== '(') continue;
    let depth = 1, next = index + 2;
    const parts = [];
    while (next < tokens.length && depth) {
      const token = tokens[next];
      if (token.text === '(') depth++;
      if (token.text === ')') depth--;
      // 字符串化忽略两端空白，把中间空白/注释序列变成一个空格。
      if (depth) parts.push([token.text, parts.length > 0 && token.start > tokens[next - 1].end]);
      next++;
    }
    calls.push([tokens[index].text, parts]);
  }
  return { tokens: tokens.map(token => token.text), macroDefinitions:macroDefinitions(source), stringizedArguments: calls };
}

export function formatCpp(api, source, filename, style) {
  const config = JSON.parse(style);
  const names = whitespaceSensitiveMacros(source, config.WhitespaceSensitiveMacros ?? []);
  const formatted = api.format(source, filename, JSON.stringify({ ...config, WhitespaceSensitiveMacros: names }));
  if (JSON.stringify(cppMeaning(source, names)) !== JSON.stringify(cppMeaning(formatted, names))) {
    throw new Error(`${filename}: 格式化改变了 C++ token 或字符串化实参的空白，未写入`);
  }
  return formatted;
}
