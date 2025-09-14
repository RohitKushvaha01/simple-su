# simple-su

A minimal **SUID `su` binary** for Unix-like systems (mainly Android).  
It allows running commands with root privileges when properly installed with the SUID bit.

---

## ⚙️ Setup

Compile the binary:

```sh
gcc simple_su.c -o simple_su
````

Set the correct ownership and permissions:

```sh
su -c "chown root:root simple_su"
su -c "chmod +xs simple_su"
```

---

## 🚀 Usage

Run a command as root:

```sh
./simple_su whoami
```

Open a root shell:

```sh
./simple_su
```
