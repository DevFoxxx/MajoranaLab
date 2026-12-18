#!/usr/bin/env bash
# Exercise every registered lab from one reader window on a private X server.
set -euo pipefail
cd "${1:-build}"
timeout 150 xvfb-run -a -s '-screen 0 1600x1200x24' bash -euo pipefail <<'CHECK'
book=handbook/majorana-handbook
"$book" &
pid=$!
trap 'kill "$pid" 2>/dev/null || true' EXIT
win=$(timeout 8 xdotool search --onlyvisible --sync --limit 1 --name MajoranaLab)
xdotool windowfocus "$win" windowmove "$win" 0 0
reader_title=$(xdotool getwindowname "$win")
await_title() {
    local expected=$1 title
    for attempt in {1..100}; do
        title=$(xdotool getwindowname "$win")
        if [[ "$title" == "$expected" ]]; then
            [[ $(xdotool search --onlyvisible --name MajoranaLab) == "$win" ]]
            return
        fi
        sleep .03
    done
    echo "Expected '$expected' in window $win, found '$title'" >&2
    exit 1
}
count=0
while IFS=$'\t' read -r id title; do
    echo "Checking $id"
    if ((count > 0)); then xdotool key Right; fi
    xdotool key Return d
    await_title "MajoranaLab  /  $title"
    sleep .08
    xdotool key p period bracketright bracketleft F2
    sleep .06
    xdotool key Escape
    await_title "$reader_title"
    count=$((count+1))
done < <("$book" list)
((count > 0))
xdotool windowsize "$win" 720 1050
xdotool key slash
xdotool type --delay 25 photoelectric
xdotool key Return End d
await_title "MajoranaLab  /  Light quanta and photoemission"
xdotool key F1 F1 Escape
await_title "$reader_title"
xdotool key q
wait "$pid"
trap - EXIT
echo "$count reader routes passed"
CHECK
