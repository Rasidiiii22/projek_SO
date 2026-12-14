#!/bin/sh
echo "[SeraServer-Systemd] Inisialisasi layanan server ARM64 - Token: KEL02-SERA-2026" > /dev/kmsg
mkdir -p /var/www/html /srv/ftp
echo "<h1>SeraServer OS ARM64 (Buildroot + systemd) - Token: KEL02-SERA-2026</h1>" > /var/www/html/index.html
chmod 755 /usr/local/bin/seraserver-init.sh
