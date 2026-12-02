#!/bin/sh
# Picks up the resumable decomp.me download's part files from ~/Downloads as they arrive (every 3 minutes): moves each
# into data/decompme/ compressed (they're large text, ~85 MB each), imports them, and for PS2 compiles and compares
# the new scratches with Outbreak, then refreshes data/outbreak-carryover.tsv. PSP and PS3 files are moved and
# compressed only (the collection is PS1 and PS2). Stops when every platform that started has its "complete" file,
# or after 48 hours.
#   sh tools/catalog/watch_decompme.sh        (run from the repository root; progress in data/decompme/watch.log)
P=/Library/Frameworks/Python.framework/Versions/3.13/bin/python3.13
D=data/decompme
mkdir -p "$D"
LOG="$D/watch.log"
start=$(date +%s)
for f in "$D"/decompme-*.json; do                     # earlier, uncompressed copies
  [ -f "$f" ] && gzip -f "$f"
done
while :; do
  new_ps2=0; new_ps1=0
  for f in "$HOME"/Downloads/decompme-*.json; do
    [ -f "$f" ] || continue
    name=$(basename "$f" | sed 's/ ([0-9]*)//')          # Safari may add " (1)" to a repeated name
    a=-1; b=$(stat -f %z "$f"); while [ "$a" != "$b" ]; do sleep 5; a=$b; b=$(stat -f %z "$f"); done
    gzip -c "$f" > "$D/$name.gz" && rm "$f"
    case "$name" in decompme-ps2-*) new_ps2=1 ;; decompme-ps1-*) new_ps1=1 ;; esac
  done
  if [ $new_ps2 = 1 ] || [ $new_ps1 = 1 ]; then
    echo "$(date '+%H:%M') parts: ps2 $(ls $D/decompme-ps2-part-* 2>/dev/null | wc -l | tr -d ' '), ps1 $(ls $D/decompme-ps1-part-* 2>/dev/null | wc -l | tr -d ' '); $(df -h / | tail -1 | awk '{print $4}') free" >> "$LOG"
    $P -I tools/catalog/decompme.py 2>&1 | tail -1 >> "$LOG"
  fi
  if [ $new_ps2 = 1 ]; then
    $P -I tools/build/decompme_outbreak.py "$HOME/Developer/outbreak-decomp/scratch-decompme" 2>&1 | tail -2 >> "$LOG"
    $P -I tools/build/carryover.py "$HOME/Developer/outbreak-decomp/repos/Outbreak-decomp" hab3x 2>&1 | tail -1 >> "$LOG"
  fi
  left=""
  for p in ps2 ps1 psp ps3; do                         # ps2 and ps1 must finish; psp and ps3 only once started
    ls "$D"/decompme-$p-complete.json* >/dev/null 2>&1 && continue
    case $p in ps2|ps1) left="$left $p" ;; *) ls "$D"/decompme-$p-part-* >/dev/null 2>&1 && left="$left $p" ;; esac
  done
  [ -z "$left" ] && { echo "$(date '+%H:%M') all downloads complete" >> "$LOG"; tail -12 "$LOG"; exit 0; }
  [ $(( $(date +%s) - start )) -gt 172800 ] && { echo "stopped after 48 hours (left:$left)" >> "$LOG"; tail -12 "$LOG"; exit 1; }
  sleep 180
done
