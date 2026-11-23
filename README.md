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

## Rencana Target Tahap 2 (ARM64 & Modifikasi Kernel)
* **Use Case:** Server web/file ringan
* **Arsitektur:** ARM64 (`aarch64`)
* **Sistem Init:** `systemd`
* **Modifikasi Kernel:** B3 (*Character Device Ring Buffer Log*)
