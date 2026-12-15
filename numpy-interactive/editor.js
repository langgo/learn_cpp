const token = /#[^\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|\b(?:and|as|assert|break|class|continue|def|del|elif|else|except|False|finally|for|from|global|if|import|in|is|lambda|None|nonlocal|not|or|pass|raise|return|True|try|while|with|yield)\b|\b(?:0[xX][a-fA-F\d]+|\d+(?:\.\d*)?(?:[eE][+-]?\d+)?)\b/g;

function codeLine(source) {
  const line = document.createElement('span');
  line.className = 'code-row';
  let offset = 0;
  for (const {0: text, index} of source.matchAll(token)) {
    line.append(source.slice(offset, index));
    const item = document.createElement('span');
    item.className = text[0] === '#' ? 't-comment' : /^["']/.test(text) ? 't-string' : /^\d/.test(text) ? 't-number' : 't-keyword';
    item.textContent = text;
    line.append(item);
    offset = index + text.length;
  }
  line.append(source.slice(offset) || ' ');
  return line;
}

export class LessonEditor {
  constructor(textarea, highlight, gutter, {onEdit, onLine, onRun}) {
    this.textarea = textarea;
    this.highlight = highlight;
    this.gutter = gutter;
    textarea.addEventListener('scroll', () => this.syncScroll());
    textarea.addEventListener('input', onEdit);
    textarea.addEventListener('keydown', event => {
      if ((event.ctrlKey || event.metaKey) && event.key === 'Enter') {
        event.preventDefault();
        onRun();
      } else if (!event.ctrlKey && !event.metaKey && !event.altKey) {
        const start = textarea.selectionStart;
        if (event.key === 'Tab' && !event.shiftKey && start === textarea.selectionEnd) {
          event.preventDefault();
          this.insert(' '.repeat(4 - (start - this.lineStart(start)) % 4));
        } else if (event.key === 'Enter' && start === textarea.selectionEnd) {
          event.preventDefault();
          const prefix = textarea.value.slice(this.lineStart(start), start);
          const indent = prefix.match(/^\s*/)[0] + (prefix.trimEnd().endsWith(':') ? '    ' : '');
          this.insert('\n' + indent);
        }
      }
    });
    gutter.addEventListener('click', event => {
      const button = event.target.closest('button[data-line]');
      if (button) onLine(Number(button.dataset.line));
    });
  }

  get value() { return this.textarea.value; }
  set value(source) { this.textarea.value = source; this.textarea.scrollTop = 0; this.textarea.scrollLeft = 0; }
  lineStart(offset) { return offset > 0 ? this.value.lastIndexOf('\n', offset - 1) + 1 : 0; }

  insert(text) {
    // Use the browser editing transaction for normal undo support.
    if (!document.execCommand('insertText', false, text)) {
      this.textarea.setRangeText(text, this.textarea.selectionStart, this.textarea.selectionEnd, 'end');
      this.textarea.dispatchEvent(new Event('input'));
    }
  }

  lineFor(focus) {
    if (!focus) return 0;
    const offset = this.value.indexOf(focus);
    return offset >= 0 ? this.value.slice(0, offset).split('\n').length : 0;
  }

  reveal(line, select = false) {
    if (!line) return;
    const rowHeight = parseFloat(getComputedStyle(this.textarea).lineHeight);
    this.textarea.scrollTop = Math.max(0, line * rowHeight - this.textarea.clientHeight / 2);
    if (select) {
      const lines = this.value.split('\n');
      const start = lines.slice(0, line - 1).reduce((sum, item) => sum + item.length + 1, 0);
      this.textarea.focus({preventScroll: true});
      this.textarea.setSelectionRange(start, start + (lines[line - 1]?.length || 0));
    }
    this.syncScroll();
  }

  paint(focused, diagnostic) {
    const code = document.createDocumentFragment();
    const numbers = document.createDocumentFragment();
    this.value.split('\n').forEach((source, index) => {
      const number = index + 1;
      const line = codeLine(source);
      const button = document.createElement('button');
      button.type = 'button';
      button.tabIndex = -1;
      button.dataset.line = number;
      button.textContent = number;
      button.title = '定位第 ' + number + ' 行';
      for (const target of [line, button]) {
        target.classList.toggle('focused', number === focused);
        target.classList.toggle('error', number === diagnostic);
      }
      code.append(line);
      numbers.append(button);
    });
    this.highlight.replaceChildren(code);
    this.gutter.replaceChildren(numbers);
    this.syncScroll();
  }

  syncScroll() {
    this.highlight.scrollTop = this.gutter.scrollTop = this.textarea.scrollTop;
    this.highlight.scrollLeft = this.textarea.scrollLeft;
  }
}
