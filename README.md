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


---

## Ringkasan Tahap 2 (Buildroot Cross-Compilation — ARM64 & Driver Kernel B3)

Pada **Tahap 2**, sistem operasi dibangun dari kode sumber menggunakan **Buildroot (2024.02.11)** untuk arsitektur target **ARM64 (`aarch64`)** yang dijalankan di atas emulator **QEMU (`virt`)**. Sistem menggunakan **`systemd`** sebagai *init system*, dilengkapi paket layanan **Server Web/File**, *RootFS overlay* kustom, serta pengembangan modul driver kernel Linux karakter (**Bagian B3: Character Device Ring Buffer Log**) yang diakses melalui `/dev/seraserver`.

### Spesifikasi Sistem Tahap 2
* **Base Builder:** Buildroot 2024.02.11 (`qemu_aarch64_virt_defconfig`)
* **Arsitektur Target:** ARM64 (`aarch64` / Cortex-A53)
* **Kernel Linux:** Linux 6.1.44 (`Image`)
* **Sistem Init:** `systemd`
* **Token Unik Kelompok:** `KEL02-SERA-2026`
* **Paket Layanan Server:** `nginx` (Web Server), `vsftpd` (FTP Server), `openssh` (SSH Server), `htop` (Monitoring)
* **Modifikasi Kernel (B3):** Modul driver karakter `seraserver_ringbuf.ko` (`/dev/seraserver`) + utilitas uji *user-space* `/usr/bin/uji_ringbuf`

### Struktur Direktori `tahap-2/`

```text
tahap-2/
├── packages-built.txt                      # Daftar paket hasil kompilasi Buildroot
├── configs/
│   ├── buildroot.config                    # Konfigurasi lengkap Buildroot (.config)
│   ├── linux-arm64.config                  # Konfigurasi kernel Linux 6.1.44 ARM64
│   ├── seraserver_fragment.config          # Fragmen kustomisasi systemd, paket server, & B3
│   └── users.txt                           # Tabel akun non-root (admin-sera)
├── scripts/
│   └── run.sh                              # Skrip peluncur emulator QEMU ARM64
└── seraserver-ext/                         # Direktori BR2_EXTERNAL SeraServer OS
    ├── external.desc
    ├── external.mk
    ├── Config.in
    ├── board/seraserver/rootfs-overlay/
    │   ├── etc/hostname                    # Identitas hostname (seraserver)
    │   ├── etc/issue                       # Banner login memuat token unik kelompok
    │   ├── etc/systemd/system/
    │   │   └── seraserver-boot.service     # Unit layanan systemd otomatis saat boot
    │   └── usr/local/bin/
    │       └── seraserver-init.sh          # Skrip inisialisasi direktori & halaman web
    └── package/seraserver-ringbuf/
        ├── Config.in
        ├── Makefile
        ├── seraserver-ringbuf.mk           # Integrasi kompilasi modul kernel & CLI ke Buildroot
        ├── seraserver_ringbuf.c            # Kode sumber driver karakter B3 (/dev/seraserver)
        └── uji_ringbuf.c                   # Program uji user-space (open, write, read, release)
```

### Cara Menjalankan & Menguji di QEMU
```bash
# 1. Jalankan emulator QEMU ARM64 menggunakan skrip run.sh
./tahap-2/scripts/run.sh

# 2. Login sebagai root (tanpa password) atau admin-sera (password: seraserver)
# 3. Uji modul driver kernel B3 & perangkat karakter /dev/seraserver
modprobe seraserver_ringbuf
uji_ringbuf
dmesg | tail -n 10
```

---

## KONFIGURASI & KODE TAHAP 2 (PEMBAGIAN KONTRIBUSI ANGGOTA)

### 1. (RASIDI — 251011087) [Tingkat: Sangat Tinggi — Driver Kernel C Character Device Ring Buffer B3]
- `tahap-2/seraserver-ext/package/seraserver-ringbuf/seraserver_ringbuf.c`
  + Target di sistem: Modul kernel `/lib/modules/6.1.44/updates/seraserver_ringbuf.ko` & perangkat karakter `/dev/seraserver`
  + **Keterangan:** Mengimplementasikan driver karakter Linux berkapasitas 1024-byte dengan struktur *circular ring buffer*, sinkronisasi `mutex`, serta operasi sistem berkas `open`, `read`, `write`, dan `release` yang mencantumkan token unik `KEL02-SERA-2026`.

### 2. (AHMAD MUZAKKY — 251011036) [Tingkat: Tinggi — Program Pengujian User-Space B3]
- `tahap-2/seraserver-ext/package/seraserver-ringbuf/uji_ringbuf.c`
  + Target di sistem: `/usr/bin/uji_ringbuf`
  + **Keterangan:** Membangun program pengujian ruang pengguna (*user-space*) berbahasa C menggunakan *system call* `open()`, `write()`, `read()`, dan `close()` untuk memverifikasi baca/tulis log ke `/dev/seraserver`.

### 3. (A. ALISSIA SAFITRI — 251011078) [Tingkat: Tinggi — Integrasi Paket Eksternal & Modul Kernel Buildroot]
- `tahap-2/seraserver-ext/package/seraserver-ringbuf/seraserver-ringbuf.mk` & `Makefile`
  + Target di sistem: Sistem *build* `BR2_EXTERNAL_SERASERVER_PATH`
  + **Keterangan:** Menghubungkan kompilasi modul kernel luar pohon (*out-of-tree*) `$(eval $(kernel-module))` dan kompilasi silang utilitas `uji_ringbuf` ke dalam alur *build* Buildroot ARM64.

### 4. (NAUFAL GAHRAL AHDIAN — 251011093) [Tingkat: Menengah-Tinggi — Fragmen Konfigurasi Buildroot & Paket Server]
- `tahap-2/configs/seraserver_fragment.config`
  + Target di sistem: `.config` Buildroot (`qemu_aarch64_virt_defconfig`)
  + **Keterangan:** Mengonfigurasi pemilihan *init system* `systemd` (`BR2_INIT_SYSTEMD=y`), paket layanan server (`nginx`, `vsftpd`, `openssh`), *RootFS overlay*, serta aktivasi paket driver kernel B3.

### 5. (MUH. QURANTA DRAJAD UNTARA — 251011096) [Tingkat: Menengah-Tinggi — Skrip Eksekusi & Jaringan QEMU ARM64]
- `tahap-2/scripts/run.sh`
  + Target eksekusi: Host Ubuntu (`qemu-system-aarch64`)
  + **Keterangan:** Menyusun skrip peluncur emulator QEMU arsitektur `virt` (Cortex-A53, 2 vCPU, RAM 1024 MB) lengkap dengan *port forwarding* jaringan (SSH `2222->22` dan HTTP `8080->80`) serta pemasangan citra *disk* `rootfs.ext4`.

### 6. (IMEL — 251011073) [Tingkat: Menengah — Unit Layanan Otomatis Systemd]
- `tahap-2/seraserver-ext/board/seraserver/rootfs-overlay/etc/systemd/system/seraserver-boot.service`
  + Target di sistem: `/etc/systemd/system/seraserver-boot.service`
  + **Keterangan:** Mendefinisikan unit layanan `systemd` bertipe `oneshot` yang aktif otomatis pada target `multi-user.target` saat sistem *booting*.

### 7. (KHAIRUL IKMAL — 251011026) [Tingkat: Menengah — Skrip Inisialisasi Layanan Server]
- `tahap-2/seraserver-ext/board/seraserver/rootfs-overlay/usr/local/bin/seraserver-init.sh`
  + Target di sistem: `/usr/local/bin/seraserver-init.sh`
  + **Keterangan:** Skrip eksekusi awal yang mencatat log ke `/dev/kmsg`, menyiapkan direktori *web root* (`/var/www/html`) beserta halaman indeks `nginx`, dan direktori FTP (`/srv/ftp`).

### 8. (ANDI AHMAD ARFAN — 251011033) [Tingkat: Dasar-Menengah — Tabel Pengguna Non-Root Buildroot]
- `tahap-2/configs/users.txt`
  + Target di sistem: `/etc/passwd` & `/etc/shadow` pada RootFS target
  + **Keterangan:** Mendaftarkan pengguna administrator non-root `admin-sera` beserta direktori *home* `/home/admin-sera` saat pembuatan *RootFS*.

### 9. (ANDIKA YUSUF MAULANA — 251011104) [Tingkat: Dasar — Banner Login & Token Unik Kelompok]
- `tahap-2/seraserver-ext/board/seraserver/rootfs-overlay/etc/issue`
  + Target di sistem: `/etc/issue`
  + **Keterangan:** Mengatur tampilan *banner* antarmuka konsol sebelum *login* yang menampilkan identitas **SeraServer OS 2.0 (ARM64)** dan token unik kelompok **`KEL02-SERA-2026`**.

### 10. (ALIM WAHIDIN DWIPUTRA — 251011118) [Tingkat: Dasar — Definisi Struktur BR2_EXTERNAL & Hostname]
- `tahap-2/seraserver-ext/external.desc`, `Config.in`, `external.mk`, & `etc/hostname`
  + Target di sistem: Direktori ekstensi Buildroot & `/etc/hostname`
  + **Keterangan:** Mendefinisikan metadata pohon ekstensi eksternal `SERASERVER` pada Buildroot serta menetapkan nama *host* sistem menjadi `seraserver`.
