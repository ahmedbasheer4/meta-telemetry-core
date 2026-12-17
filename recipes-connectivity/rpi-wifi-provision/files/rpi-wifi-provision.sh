#!/bin/sh
set -eu

CONF_DST="/etc/wpa_supplicant/wpa_supplicant-wlan0.conf"
MOUNTED_TMP=0
BOOT_SRC=""

if [ -f /boot/wpa_supplicant.conf ]; then
    BOOT_SRC="/boot/wpa_supplicant.conf"
elif [ -b /dev/mmcblk0p1 ]; then
    mkdir -p /run/boot-fat
    if mount -o ro /dev/mmcblk0p1 /run/boot-fat 2>/dev/null; then
        MOUNTED_TMP=1
        if [ -f /run/boot-fat/wpa_supplicant.conf ]; then
            BOOT_SRC="/run/boot-fat/wpa_supplicant.conf"
        fi
    fi
fi

if [ -n "$BOOT_SRC" ]; then
    mkdir -p /etc/wpa_supplicant
    tr -d '\r' < "$BOOT_SRC" > "$CONF_DST"
    chmod 0600 "$CONF_DST"
fi

if [ "$MOUNTED_TMP" -eq 1 ]; then
    umount /run/boot-fat 2>/dev/null || true
fi

for rf in /sys/class/rfkill/rfkill*/soft; do
    [ -w "$rf" ] && echo 0 > "$rf" || true
done

if [ ! -s "$CONF_DST" ]; then
    echo "Missing Wi-Fi config at $CONF_DST and /boot/wpa_supplicant.conf" >&2
    exit 1
fi
