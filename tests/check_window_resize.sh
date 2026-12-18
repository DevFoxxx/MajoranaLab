#!/usr/bin/env bash
# Run from the repository root with a Release or Debug build in build/.
# A private X server keeps keyboard events away from the user's desktop.
set -eu
cd "${1:-build}"
timeout 180 xvfb-run -a -s '-screen 0 1920x1200x24' bash -eu <<'CHECK'
find_window() {
    timeout 5 xdotool search --onlyvisible --sync --limit 1 --name MajoranaLab
}
check_size() {
    local window
    window=$(find_window)
    xdotool getwindowgeometry "$window" | grep -q "Geometry: ${1}x${2}$"
    xdotool windowfocus "$window"
}
for demo in demos/*/*_demo; do
    echo "$demo"
    "$demo" &
    pid=$!
    win=$(find_window)
    xdotool windowfocus "$win" key space
    for dimensions in '1440 820' '720 1080' '640 360' '1024 768'; do
        read -r width height <<< "$dimensions"
        xdotool windowsize "$win" "$width" "$height"
        sleep 0.2
        check_size "$width" "$height"
    done
    xdotool key p period bracketleft bracketright F2
    sleep .15
    xdotool key F2 F2 Right Up m
    sleep .15
    xdotool key F1
    sleep .15
    xdotool key F1 r
    xdotool key F11
    sleep 0.5
    check_size 1920 1200
    xdotool key F11
    sleep 0.5
    check_size 1024 768
    xdotool key Escape
    wait "$pid"
done
CHECK
