#!/bin/sh
# openWRTgames installer - TEAM a.r.g.
#
# Run this ON YOUR ROUTER (log in with: ssh root@192.168.1.1):
#
#   wget -qO- https://raw.githubusercontent.com/T-arg/openWRTgames/main/install.sh | sh
#
# Installs all games, then type  games  to pick one.
# Only some games:   wget -qO- .../install.sh | sh -s sirene yumyum
# Remove them all:   wget -qO- .../install.sh | sh -s remove

REPO="${OWG_REPO:-https://raw.githubusercontent.com/T-arg/openWRTgames/main}"
DEST="${OWG_DEST:-/usr/bin}"

# folder:command:title
GAMES="
EscaperDroid:escaper-droid:Escaper Droid
ChickenCross:chickencross:Why Did the Chicken Cross the Road
YumYum:yumyum:YUM YUM
BlobAttack:blobattack:Blob Attack
Begemmed:begemmed:BEGEMMED
MysticBalloon:mysticballoon:Mystic Balloon
TrollyFish:trollyfish:Trolly Fish
VirusLQP79:viruslqp79:VIRUS LQP-79
Sirene:sirene:Sirene
Arduventure:arduventure:Arduventure
"

say()  { printf '%s\n' "$*"; }
fail() { printf '\n  ERROR: %s\n\n' "$*" >&2; exit 1; }

# ---- remove ------------------------------------------------------------
if [ "$1" = "remove" ] || [ "$1" = "uninstall" ]; then
  say "$GAMES" | while IFS=: read -r dir cmd title; do
    [ -n "$cmd" ] && rm -f "$DEST/$cmd"
  done
  rm -f "$DEST/games"
  say "  All games removed. Your saved games stay in /root (.*.sav)."
  exit 0
fi

# ---- which processor? --------------------------------------------------
case "$(uname -m)" in
  armv7*)        ARCH=armv7 ;;
  x86_64|amd64)  ARCH=x86_64 ;;
  *) fail "this router has a $(uname -m) processor. The games are made for armv7 (32-bit ARM) and x86_64 for now.
         Please open an issue on https://github.com/T-arg/openWRTgames so we know which router you have." ;;
esac

# ---- how to download? --------------------------------------------------
if command -v wget >/dev/null 2>&1; then
  get() { wget -q -O "$2" "$1"; }
elif command -v curl >/dev/null 2>&1; then
  get() { curl -fsSL -o "$2" "$1"; }
else
  fail "no wget or curl found. Install one with: apk add wget  (or: opkg install wget)"
fi

# ---- which games? ------------------------------------------------------
WANT="$*"
say ""
say "  openWRTgames by TEAM a.r.g.  -  installing for $ARCH into $DEST"
say ""

n=0
TMP="/tmp/openwrtgames.$$"
for line in $(say "$GAMES" | tr ' ' '_'); do
  dir=$(say "$line" | cut -d: -f1)
  cmd=$(say "$line" | cut -d: -f2)
  title=$(say "$line" | cut -d: -f3- | tr '_' ' ')
  [ -z "$cmd" ] && continue
  if [ -n "$WANT" ]; then
    case " $WANT " in *" $cmd "*) ;; *) continue ;; esac
  fi
  printf '  %-36s' "$title"
  if get "$REPO/$dir/bin/$cmd-$ARCH" "$TMP" && [ -s "$TMP" ]; then
    mv "$TMP" "$DEST/$cmd" && chmod 755 "$DEST/$cmd" || fail "could not write $DEST/$cmd (is the router full? check with: df -h)"
    say "ok  ->  $cmd"
    n=$((n + 1)); last=$cmd
  else
    rm -f "$TMP"
    say "download failed"
  fi
done

[ "$n" -eq 0 ] && fail "nothing was installed. Check the internet connection of the router (and the game names you typed)."

# ---- the 'games' menu --------------------------------------------------
cat > "$DEST/games" <<'MENU'
#!/bin/sh
# games - pick one of the installed openWRTgames (TEAM a.r.g.)
LIST="escaper-droid:Escaper Droid
chickencross:Why Did the Chicken Cross the Road
yumyum:YUM YUM
blobattack:Blob Attack
begemmed:BEGEMMED
mysticballoon:Mystic Balloon
trollyfish:Trolly Fish
viruslqp79:VIRUS LQP-79
sirene:Sirene
arduventure:Arduventure"
while :; do
  printf '\n  \033[1;33mopenWRTgames\033[0m by TEAM a.r.g.\n\n'
  i=0; CMDS=""
  IFS='
'
  for l in $LIST; do
    c=${l%%:*}; t=${l#*:}
    [ -x "/usr/bin/$c" ] || continue
    i=$((i + 1)); CMDS="$CMDS $c"
    printf '   \033[1;36m%2d\033[0m  %s\n' "$i" "$t"
  done
  unset IFS
  [ "$i" -eq 0 ] && { echo "  No games installed."; exit 1; }
  printf '\n    q  quit\n\n  Which game? '
  read -r k || exit 0
  case "$k" in q|Q|'') exit 0 ;; esac
  j=0; pick=""
  for c in $CMDS; do j=$((j + 1)); [ "$j" = "$k" ] && pick=$c; done
  [ -n "$pick" ] && "/usr/bin/$pick"
done
MENU
chmod 755 "$DEST/games"

say ""
say "  Done! $n game(s) installed."
say ""
say "  Type   games   to choose a game, or start one directly, e.g.   $last"
say "  Your terminal window must be at least 128 x 32 characters."
say ""
