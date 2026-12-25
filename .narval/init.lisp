;; Project config: evaluated when one of this project's files is
;; opened, once the project is trusted (project-trust, CTRL-x p t).
;; A (define ...) here only applies while one of its buffers is
;; active; PROJECT-ROOT holds the project's root. map-key and
;; add-hook still act on the whole editor.
;;
;; Uncomment a setting to override it for this project. Each shows
;; the value your init.lisp gives it. Save, then CTRL-x p t reloads.
;; (settings) lists the values in effect.

;; Where this project's language servers start, relative to
;; PROJECT-ROOT, without asking; #f never starts them. Otherwise
;; you're asked once and the answer is remembered
;; (project-lsp-forget, CTRL-x p L, asks again).
;; (define LSP-ROOT "")

;; Spaces TAB inserts, and the width tabs in a file are expanded to.
;; (define TAB-LENGTH 2)

;; Extra CTRL-x CTRL-c presses needed to quit with unsaved changes.
;; (define QUIT-TIMES 1)

;; Offer to start the language server registered for a file's extension.
;; (define LSP #t)

;; Complete words from the open files and the project's, filling what the language server leaves (all of it without one).
;; (define WORD-COMPLETION #t)

;; Show the line-number gutter.
;; (define LINE-NUMBERS #t)

;; Show the keys under a pending prefix (CTRL-x ...) and M-x matches.
;; (define WHICH-KEY #t)

;; Show the called function's signature when "(" or "," is typed.
;; (define LSP-SIGNATURE-HELP #t)

;; Accept completions with tab stops (function arguments, ...): TAB moves between them. Read when a server starts.
;; (define LSP-SNIPPETS #t)

;; Seconds between autosave copies of modified files (~/.narval/autosave/); 0 turns it off.
;; (define AUTOSAVE-INTERVAL 15)

;; Reopen a project's files, cursors and panes when narval starts in it without a file.
;; (define SESSION-RESTORE #t)

;; Pin the definitions enclosing the top of a pane (function, struct) to its first rows.
;; (define STICKY-SCROLL #t)

;; Show the definitions the cursor is in (struct > function) in the status bar.
;; (define BREADCRUMBS #t)

;; Show a line's error or warning message after its text.
;; (define INLINE-DIAGNOSTICS #t)

;; Show the server's inlay hints (parameter names, deduced types) inside lines.
;; (define INLAY-HINTS #t)

;; Mark the other uses of the name under the cursor (the language server's document highlights).
;; (define DOCUMENT-HIGHLIGHT #t)

;; Colour names by what the language server says they are (function, parameter, type, macro ...).
;; (define SEMANTIC-TOKENS #t)

;; While the debugger is paused, show the variables' values after the lines that use them.
;; (define DEBUG-INLINE-VALUES #t)

;; Mouse wheel scrolls the pane under the pointer, a left click places the cursor, dragging selects.
;; (define MOUSE #t)

;; Scroll the other way from the wheel or trackpad (else the way the system is set to).
;; (define MOUSE-REVERSE-SCROLL #f)

;; Ask the terminal to report Ctrl+digit, Ctrl+punctuation and Ctrl+Shift+letter keys too.
;; (define EXTENDED-KEYS #t)

;; narval-gui's font size, in points (GUI-FONT, a .ttf/.otf/.ttc path, picks the font).
;; (define GUI-FONT-SIZE 14)

;; Lines of output a terminal pane keeps above its screen (older ones are dropped); 0 keeps them all.
;; (define TERMINAL-SCROLLBACK 10000)

