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
echo "Checking Extra navigation and controls"
xdotool key x d
await_title "MajoranaLab  /  Young's double slit"
xdotool key 1 2 1 2 f f f f c w l F1 F1 Escape
await_title "$reader_title"
# Left must stay on the first experiment while the Extra index is active.
xdotool key Left Right d
await_title "MajoranaLab  /  Foucault's pendulum"
xdotool key t a Left Up t Escape
await_title "$reader_title"
xdotool key Right d
await_title "MajoranaLab  /  Rutherford's gold foil"
xdotool key p z c period Escape
await_title "$reader_title"
xdotool key Right d
await_title "MajoranaLab  /  Stern–Gerlach spin filters"
xdotool key m m m m Up c Escape
await_title "$reader_title"
xdotool key x Home d
await_title "MajoranaLab  /  Velocity and Acceleration in 2D"
xdotool key Escape
await_title "$reader_title"
xdotool key q
wait "$pid"
trap - EXIT
echo "$count reader routes passed"
CHECK
