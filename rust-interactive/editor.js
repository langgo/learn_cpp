// A native textarea remains the editing surface. Highlighting is presentation only.
const rustToken = /\/\/[^\n]*|\/\*[\s\S]*?\*\/|(?:br|r)(#+)?"[\s\S]*?"\1|b?"(?:\\.|[^"\\])*"|b?'(?:\\.|[^'\\\n])'|'[A-Za-z_][A-Za-z_0-9]*|\b(?:as|async|await|break|const|continue|crate|dyn|else|enum|extern|false|fn|for|if|impl|in|let|loop|match|mod|move|mut|pub|ref|return|self|Self|static|struct|super|trait|true|type|unsafe|use|where|while|yield)\b|\b(?:0[xX][\da-fA-F_]+|0[bB][01_]+|0[oO][0-7_]+|\d[\d_]*(?:\.\d[\d_]*)?(?:[eE][+-]?[\d_]+)?)(?:u(?:8|16|32|64|128|size)|i(?:8|16|32|64|128|size)|f(?:32|64))?\b|\b[A-Za-z_]\w*!/g;

function highlightedLines(source) {
  const rows = [document.createElement('span')];
  const append = (text, style) => {
    text.split('\n').forEach((part, index) => {
      if (index) rows.push(document.createElement('span'));
      const node = style ? document.createElement('span') : document.createTextNode(part);
      if (style) { node.className = style; node.textContent = part; }
      rows.at(-1).append(node);
    });
  };
  let offset = 0;
  for (const match of source.matchAll(rustToken)) {
    append(source.slice(offset, match.index));
    const text = match[0];
    const style = text.startsWith('//') || text.startsWith('/*') ? 't-comment' : /^(?:b?"|(?:br|r)#*"|b?'.*'$)/.test(text) ? 't-string' : /^\d/.test(text) ? 't-number' : text.endsWith('!') ? 't-macro' : 't-keyword';
    append(text, style);
    offset = match.index + text.length;
  }
  append(source.slice(offset));
  rows.forEach(row => { row.className = 'code-row'; if (!row.textContent) row.append(' '); });
  return rows;
}

export class LessonEditor {
  constructor(textarea, highlight, gutter, {onEdit, onLine, onRun}) {
    this.textarea = textarea;
    this.highlight = highlight;
    this.gutter = gutter;
    textarea.addEventListener('scroll', () => this.syncScroll());
    textarea.addEventListener('input', onEdit);
    textarea.addEventListener('click', () => onLine(this.currentLine()));
    textarea.addEventListener('keyup', event => { if (/^(Arrow|Page|Home|End)/.test(event.key)) onLine(this.currentLine()); });
    textarea.addEventListener('keydown', event => {
      if ((event.ctrlKey || event.metaKey) && event.key === 'Enter') { event.preventDefault(); onRun(); }
      else if (event.key === 'Tab') {
        event.preventDefault();
        const start = textarea.selectionStart;
        const end = textarea.selectionEnd;
        const lineStart = this.lineStart(start);
        if (start === end && !event.shiftKey) this.insert(' '.repeat(4 - (start - lineStart) % 4));
        else {
          const blockEnd = this.value.indexOf('\n', Math.max(start, end - 1));
          const until = blockEnd < 0 ? this.value.length : blockEnd;
          const block = this.value.slice(lineStart, until);
          const changed = block.split('\n').map(line => event.shiftKey ? line.replace(/^ {1,4}/, '') : '    ' + line).join('\n');
          textarea.setSelectionRange(lineStart, until);
          this.insert(changed);
          textarea.setSelectionRange(lineStart, lineStart + changed.length);
        }
      } else if (event.key === 'Enter' && !event.ctrlKey && !event.metaKey && textarea.selectionStart === textarea.selectionEnd) {
        event.preventDefault();
        const prefix = this.value.slice(this.lineStart(textarea.selectionStart), textarea.selectionStart);
        const indent = prefix.match(/^\s*/)[0] + (prefix.trimEnd().endsWith('{') ? '    ' : '');
        this.insert('\n' + indent);
      }
    });
    gutter.addEventListener('click', event => {
      const target = event.target.closest('button[data-line]');
      if (target) { const line = Number(target.dataset.line); this.reveal(line, true); onLine(line); }
    });
  }
  get value() { return this.textarea.value; }
  set value(text) { this.textarea.value = text; this.textarea.scrollTop = 0; this.textarea.scrollLeft = 0; }
  lineStart(offset) { return offset ? this.value.lastIndexOf('\n', offset - 1) + 1 : 0; }
  currentLine() { return this.value.slice(0, this.textarea.selectionStart).split('\n').length; }
  insert(text) {
    if (!document.execCommand('insertText', false, text)) {
      this.textarea.setRangeText(text, this.textarea.selectionStart, this.textarea.selectionEnd, 'end');
      this.textarea.dispatchEvent(new Event('input', {bubbles: true}));
    }
  }
  lineFor(needle) { const offset = this.value.indexOf(needle); return needle && offset >= 0 ? this.value.slice(0, offset).split('\n').length : 0; }
  reveal(line, select = false) {
    const lines = this.value.split('\n');
    line = Math.max(1, Math.min(lines.length, line));
    if (select) {
      const start = lines.slice(0, line - 1).reduce((sum, item) => sum + item.length + 1, 0);
      this.textarea.focus({preventScroll: true});
      this.textarea.setSelectionRange(start, start + lines[line - 1].length);
    }
    const height = parseFloat(getComputedStyle(this.textarea).lineHeight);
    this.textarea.scrollTop = Math.max(0, (line - 1) * height - this.textarea.clientHeight / 2);
    this.syncScroll();
  }
  paint(focused = 0, diagnosticLines = []) {
    const rows = highlightedLines(this.value);
    const numbers = rows.map((row, index) => {
      const number = index + 1;
      const button = document.createElement('button');
      button.type = 'button'; button.tabIndex = -1; button.dataset.line = number;
      button.textContent = number; button.title = '第 ' + number + ' 行 · 查看讲解';
      for (const node of [row, button]) {
        node.classList.toggle('focused', focused === number);
        node.classList.toggle('error', diagnosticLines.includes(number));
      }
      return button;
    });
    this.highlight.replaceChildren(...rows);
    this.gutter.replaceChildren(...numbers);
    this.syncScroll();
  }
  syncScroll() { this.highlight.scrollTop = this.gutter.scrollTop = this.textarea.scrollTop; this.highlight.scrollLeft = this.textarea.scrollLeft; }
}
