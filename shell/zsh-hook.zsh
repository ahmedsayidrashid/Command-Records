# Per-session command capture for cmd_records.
# Add to ~/.zshrc:
#   source /path/to/Command-Records/shell/zsh-hook.zsh

echo "Setting CMD_RECORDS_FILE to ${TMPDIR:-/tmp}/cmd_records.$$"
export CMD_RECORDS_FILE="${TMPDIR:-/tmp}/cmd_records.$$"

_cmd_records_preexec() {
  local cmd="$1"
  [[ "$cmd" == cmd_records* ]] && return
  command -v cmd_records >/dev/null 2>&1 || return
  cmd_records --record "$cmd"
}

autoload -Uz add-zsh-hook
add-zsh-hook preexec _cmd_records_preexec

_cmd_records_zshexit() {
  [[ -n "$CMD_RECORDS_FILE" ]] && rm -f "$CMD_RECORDS_FILE"
}

trap '_cmd_records_zshexit' EXIT
