# SeraServer OS — Proyek Pembuatan Distribusi Linux (Topik 2: Server Web/File)

Repository ini berisi seluruh konfigurasi sistem, skrip otomatisasi *build*, aset *branding*, dan daftar paket untuk pengembangan distribusi Linux kustom **SeraServer OS** yang berfokus pada layanan **Web Server dan File Server**.

## Informasi Kelompok
* **Topik Proyek:** Topik 2 — Distro Server Web/File
* **Nama Distro:** SeraServer OS 1.0
* **Anggota Kelompok:**
1. [Rasidi] — [251011087]
2. [Ahmad Muzakky] — [251011036]
3. [A. Alissia Safitri] — [251011078]
4. [Naufal Gahral Ahdian] — [251011093]
5. [Muh. Quranta Drajad Untara] — [251011096]
6. [Imel] — [251011073]
7. [Khairul Ikmal] — [251011026]
8. [Andi Ahmad Arfan] — [251011033]
9. [Andika Yusuf Maulana] — [251011104]
10. [Alim Wahidin Dwiputra] — [251011118]

---

## Struktur Repository

```text
projek_SO/
├── README.md                 # Dokumentasi utama proyek
└── tahap-1/                  # Artefak pembangunan Tahap 1 (Cubic Remastering)
    ├── README.md             # Dokumentasi teknis khusus Tahap 1
    ├── packages.txt          # Daftar 10 paket utama server web/file
    ├── all-packages.list     # Daftar lengkap seluruh paket Debian terpasang
    ├── assets/               # Aset visual (wallpaper & logo Plymouth)
    ├── configs/              # File konfigurasi LightDM, XFCE4, Plymouth, & OS Release
    └── scripts/              # Skrip build chroot & skrip sapaan login (first-login.sh)
```

---

## Ringkasan Tahap 1 (Cubic Remastering — x86_64)

Pada **Tahap 1**, distribusi dibangun menggunakan metode *remastering* berbasis **Ubuntu 22.04.5 LTS (Jammy Jellyfish)** dengan **Cubic (Custom Ubuntu ISO Creator)**. Lingkungan desktop bawaan diganti menjadi **XFCE4** dan **LightDM** agar ringan untuk administrasi server, serta dilengkapi tema *boot splash* **Plymouth** kustom.

### Spesifikasi Sistem Tahap 1
* **Base ISO:** `ubuntu-22.04.5-desktop-amd64.iso`
* **Arsitektur:** `x86_64` (AMD64)
* **Desktop Environment:** XFCE4
* **Display Manager:** LightDM (`lightdm-gtk-greeter`)
* **Installer:** Ubiquity + Casper

### 10 Paket Kunci Server Web/File yang Dipasang

| No | Nama Paket | Kategori | Fungsi Utama |
| :--- | :--- | :--- | :--- |
| 1 | `nginx` | Web Server | Menyajikan layanan web HTTP/HTTPS dan *reverse proxy* secara ringan. |
| 2 | `samba` | File Server | Berbagi file dan direktori lintas platform (Windows/Linux/macOS) via SMB/CIFS. |
| 3 | `vsftpd` | File Server | Layanan transfer file berbasis protokol FTP/FTPS yang cepat dan aman. |
| 4 | `openssh-server` | Remote Access | Administrasi dan akses terminal jarak jauh secara terenkripsi. |
| 5 | `ufw` | Keamanan | Pengelolaan aturan *firewall* untuk port layanan jaringan server. |
| 6 | `fail2ban` | Keamanan | Proteksi otomatis terhadap serangan *brute-force* pada SSH, Web, dan FTP. |
| 7 | `htop` | Monitoring | Pemantauan proses dan penggunaan sumber daya CPU/RAM secara *real-time*. |
| 8 | `net-tools` | Jaringan | Utilitas diagnostik antarmuka dan koneksi jaringan (`ifconfig`, `netstat`). |
| 9 | `curl` | Utilitas Web | Pengujian respons layanan HTTP/HTTPS langsung dari baris perintah. |
| 10 | `tree` | Manajemen File | Menampilkan struktur direktori *web root* dan *shared folder* secara hierarkis. |

---

## KONFIGURASI & SKRIP (PEMBAGIAN KONTRIBUSI ANGGOTA)

## KONFIGURASI & SKRIP (DIURUTKAN DARI TUGAS TERBERAT KE TERINGAN)

### 1. (RASIDI — 251011087)
- `tahap-1/scripts/build-cubic.sh`
  + Target eksekusi: Terminal *chroot* Cubic (`root@cubic:~#`)

```bash
#!/bin/bash
apt update
apt-add-repository universe -y
apt-add-repository multiverse -y

DEBIAN_FRONTEND=noninteractive apt install -y \
  xfce4 xfce4-goodies lightdm lightdm-gtk-greeter xfce4-terminal network-manager-gnome

apt purge -y ubuntu-desktop ubuntu-desktop-minimal gnome-shell gdm3 \
  libreoffice* rhythmbox* thunderbird* aisleriot gnome-mahjongg gnome-mines gnome-sudoku
apt autoremove -y

DEBIAN_FRONTEND=noninteractive apt install -y \
  nginx samba vsftpd openssh-server ufw fail2ban htop net-tools curl tree

systemctl enable nginx smbd vsftpd ssh
apt clean && rm -rf /var/lib/apt/lists/*
```
**Keterangan:** Merancang dan mengeksekusi skrip pembangunan utama sistem di lingkungan *chroot* Cubic, meliputi migrasi ke XFCE4, pembersihan *bloatware* GNOME, instalasi 10 paket server web/file, aktivasi layanan, hingga pembersihan cache ISO.

---

### 2. (AHMAD MUZAKKY — 251011036) 
- `tahap-1/scripts/first-login.sh`
  + Target di chroot: `/usr/local/bin/first-login.sh` (dipanggil melalui `/etc/bash.bashrc`)

```bash
#!/bin/bash
echo "=================================================="
echo "  Selamat Datang di SeraServer OS 1.0 (Web/File)  "
echo "=================================================="
echo "Status Layanan Utama:"
systemctl is-active --quiet nginx && echo " - Web Server (Nginx)   : AKTIF" || echo " - Web Server (Nginx)   : NONAKTIF"
systemctl is-active --quiet smbd  && echo " - File Server (Samba)  : AKTIF" || echo " - File Server (Samba)  : NONAKTIF"
systemctl is-active --quiet vsftpd && echo " - FTP Server (vsftpd)  : AKTIF" || echo " - FTP Server (vsftpd)  : NONAKTIF"
systemctl is-active --quiet ssh   && echo " - Remote Access (SSH)  : AKTIF" || echo " - Remote Access (SSH)  : NONAKTIF"
echo "--------------------------------------------------"
echo "Alamat IP Server: \$(hostname -I)"
echo "=================================================="
```
**Keterangan:** Membangun skrip otomatisasi *shell* untuk memeriksa status *daemon* `systemd` secara *real-time* (Nginx, Samba, vsftpd, SSH) dan menampilkan alamat IP aktif setiap kali sesi terminal dibuka.

---

### 3. (A. ALISSIA SAFITRI — 251011078) 
- `tahap-1/configs/plymouth/seraserver.script`
  + Target di chroot: `/usr/share/plymouth/themes/seraserver/seraserver.script`

```c
Window.SetBackgroundTopColor(0.08, 0.09, 0.12);
Window.SetBackgroundBottomColor(0.04, 0.05, 0.07);

logo.image = Image("logo.png");
logo.sprite = Sprite(logo.image);
logo.sprite.SetX(Window.GetWidth() / 2 - logo.image.GetWidth() / 2);
logo.sprite.SetY(Window.GetHeight() / 2 - logo.image.GetHeight() / 2 - 40);
logo.sprite.SetOpacity(1);

progress_box.image = Image.Text("Memuat Sistem Server...", 0.75, 0.78, 0.85, 1, "Ubuntu 11");
progress_box.sprite = Sprite(progress_box.image);
progress_box.sprite.SetX(Window.GetWidth() / 2 - progress_box.image.GetWidth() / 2);
progress_box.sprite.SetY(Window.GetHeight() / 2 + logo.image.GetHeight() / 2);
```
**Keterangan:** Mengatur kalkulasi koordinat *rendering* logo kustom `SeraServer` di tengah layar, gradasi warna latar *boot splash*, serta teks indikator *loading* pada fase *initramfs*.

---

### 4. (NAUFAL GAHRAL AHDIAN — 251011093) 
- `tahap-1/configs/xfce4/xfce4-desktop.xml`
  + Target di chroot: `/etc/skel/.config/xfce4/xfconf/xfce-perchannel-xml/xfce4-desktop.xml`

```xml
<?xml version="1.0" encoding="UTF-8"?>
<channel name="xfce4-desktop" version="1.0">
  <property name="backdrop" type="empty">
    <property name="screen0" type="empty">
      <property name="monitor0" type="empty">
        <property name="workspace0" type="empty">
          <property name="color-style" type="int" value="0"/>
          <property name="image-style" type="int" value="5"/>
          <property name="last-image" type="string" value="/usr/share/backgrounds/distro/wallpaper-distro.jpg"/>
        </property>
      </property>
      <property name="monitorVirtual1" type="empty">
        <property name="workspace0" type="empty">
          <property name="color-style" type="int" value="0"/>
          <property name="image-style" type="int" value="5"/>
          <property name="last-image" type="string" value="/usr/share/backgrounds/distro/wallpaper-distro.jpg"/>
        </property>
      </property>
    </property>
  </property>
</channel>
```
**Keterangan:** Menyusun struktur XML `xfconf` pada `/etc/skel` untuk menerapkan wallpaper kustom secara otomatis pada monitor fisik (`monitor0`) maupun lingkungan virtual (`monitorVirtual1`).

---

### 5. (MUH. QURANTA DRAJAD UNTARA — 251011096)
- `tahap-1/configs/lightdm/lightdm-gtk-greeter.conf`
  + Target di chroot: `/etc/lightdm/lightdm-gtk-greeter.conf`

```ini
[greeter]
background=/usr/share/backgrounds/distro/wallpaper-distro.jpg
theme-name=Adwaita-dark
icon-name=elementary-xfce-dark
font-name=Ubuntu 11
xft-antialias=true
xft-dpi=96
xft-hintstyle=hintslight
xft-rgba=rgb
indicators=~host;~spacer;~clock;~spacer;~session;~a11y;~power
clock-format=%H:%M
```
**Keterangan:** Mengatur tampilan antarmuka login LightDM GTK Greeter meliputi latar belakang wallpaper kustom, tema gelap, *anti-aliasing* huruf, dan indikator panel atas.

---

### 6. (IMEL — 251011073)
- `tahap-1/configs/lightdm/50-live-autologin.conf`
  + Target di chroot: `/etc/lightdm/lightdm.conf.d/50-live-autologin.conf`

```ini
[Seat:*]
autologin-guest=false
autologin-user=ubuntu
autologin-user-timeout=0
autologin-session=xfce
```
**Keterangan:** Mengonfigurasi mekanisme *autologin* tanpa kata sandi ke sesi XFCE saat booting dalam mode *Live USB / Try SeraServer*.

---

### 7. (KHAIRUL IKMAL — 251011026) 
- `tahap-1/configs/plymouth/seraserver.plymouth`
  + Target di chroot: `/usr/share/plymouth/themes/seraserver/seraserver.plymouth`

```ini
[Plymouth Theme]
Name=SeraServer
Description=Tema Boot SeraServer OS
ModuleName=script

[script]
ImageDir=/usr/share/plymouth/themes/seraserver
ScriptFile=/usr/share/plymouth/themes/seraserver/seraserver.script
```
**Keterangan:** Mendaftarkan metadata tema Plymouth **SeraServer OS** dan menghubungkan direktori aset gambar dengan skrip visualnya.

---

### 8. (ANDI AHMAD ARFAN — 251011033) 
- `tahap-1/configs/lightdm/50-xfce-default.conf`
  + Target di chroot: `/etc/lightdm/lightdm.conf.d/50-xfce-default.conf`

```ini
[Seat:*]
user-session=xfce
greeter-session=lightdm-gtk-greeter
```
**Keterangan:** Mengunci sesi desktop bawaan ke XFCE dan *greeter* ke LightDM agar sistem tidak kembali memuat sesi GNOME.

---

### 9. (ANDIKA YUSUF MAULANA — 251011104) 
- `tahap-1/configs/system/os-release`
  + Target di chroot: `/etc/os-release`

```ini
PRETTY_NAME="SeraServer OS 1.0 (Jammy)"
NAME="SeraServer OS"
VERSION_ID="1.0"
VERSION="1.0 (Jammy)"
VERSION_CODENAME=jammy
ID=seraserver
ID_LIKE=ubuntu debian
HOME_URL="https://seraserver.local"
```
**Keterangan:** Menetapkan identitas distribusi **SeraServer OS 1.0** pada standar metadata sistem operasi Linux modern.

---

### 10. (ALIM WAHIDIN DWIPUTRA — 251011118) 
- `tahap-1/configs/system/lsb-release`
  + Target di chroot: `/etc/lsb-release`

```ini
DISTRIB_ID=SeraServer
DISTRIB_RELEASE=1.0
DISTRIB_CODENAME=jammy
DISTRIB_DESCRIPTION="SeraServer OS 1.0"
```
**Keterangan:** Mengonfigurasi informasi rilis distribusi pada standar *Linux Standard Base* (LSB).


## Rencana Target Tahap 2 (ARM64 & Modifikasi Kernel)
* **Use Case:** Server web/file ringan
* **Arsitektur:** ARM64 (`aarch64`)
* **Sistem Init:** `systemd`
* **Modifikasi Kernel:** B3 (*Character Device Ring Buffer Log*)
