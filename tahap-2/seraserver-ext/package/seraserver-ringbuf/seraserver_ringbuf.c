#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>

#define DEVICE_NAME "seraserver"
#define CLASS_NAME  "seraserver_cls"
#define BUF_SIZE    1024
#define GROUP_TOKEN "KEL02-SERA-2026"

static dev_t dev_num;
static struct cdev sera_cdev;
static struct class *sera_class;
static DEFINE_MUTEX(sera_mutex);

static char ring_buf[BUF_SIZE];
static size_t head = 0;
static size_t tail = 0;
static size_t count = 0;

static void ring_push(char c) {
    ring_buf[head] = c;
    head = (head + 1) % BUF_SIZE;
    if (count == BUF_SIZE) {
        tail = (tail + 1) % BUF_SIZE;
    } else {
        count++;
    }
}

static int ring_pop(char *c) {
    if (count == 0)
        return 0;
    *c = ring_buf[tail];
    tail = (tail + 1) % BUF_SIZE;
    count--;
    return 1;
}

static int sera_open(struct inode *inodep, struct file *filep) {
    pr_info("seraserver_ringbuf [%s]: perangkat dibuka\n", GROUP_TOKEN);
    return 0;
}

static int sera_release(struct inode *inodep, struct file *filep) {
    pr_info("seraserver_ringbuf [%s]: perangkat ditutup\n", GROUP_TOKEN);
    return 0;
}

static ssize_t sera_read(struct file *filep, char __user *buffer, size_t len, loff_t *offset) {
    size_t bytes_read = 0;
    char ch;

    if (mutex_lock_interruptible(&sera_mutex))
        return -ERESTARTSYS;

    while (bytes_read < len && ring_pop(&ch)) {
        if (put_user(ch, buffer + bytes_read)) {
            mutex_unlock(&sera_mutex);
            return -EFAULT;
        }
        bytes_read++;
    }

    mutex_unlock(&sera_mutex);
    return bytes_read;
}

static ssize_t sera_write(struct file *filep, const char __user *buffer, size_t len, loff_t *offset) {
    size_t i;
    char ch;

    if (mutex_lock_interruptible(&sera_mutex))
        return -ERESTARTSYS;

    for (i = 0; i < len; i++) {
        if (get_user(ch, buffer + i)) {
            mutex_unlock(&sera_mutex);
            return -EFAULT;
        }
        ring_push(ch);
    }

    mutex_unlock(&sera_mutex);
    pr_info("seraserver_ringbuf [%s]: %zu byte ditulis ke ring buffer\n", GROUP_TOKEN, len);
    return len;
}

static struct file_operations fops = {
    .owner   = THIS_MODULE,
    .open    = sera_open,
    .read    = sera_read,
    .write   = sera_write,
    .release = sera_release,
};

static int __init sera_init(void) {
    int ret;
    const char *init_msg = "[BOOT-LOG] SeraServer RingBuffer Aktif | Token: " GROUP_TOKEN "\n";
    size_t i;

    ret = alloc_chrdev_region(&dev_num, 0, 1, DEVICE_NAME);
    if (ret < 0)
        return ret;

    cdev_init(&sera_cdev, &fops);
    ret = cdev_add(&sera_cdev, dev_num, 1);
    if (ret < 0) {
        unregister_chrdev_region(dev_num, 1);
        return ret;
    }

    sera_class = class_create(THIS_MODULE, CLASS_NAME);
    if (IS_ERR(sera_class)) {
        cdev_del(&sera_cdev);
        unregister_chrdev_region(dev_num, 1);
        return PTR_ERR(sera_class);
    }

    device_create(sera_class, NULL, dev_num, NULL, DEVICE_NAME);

    for (i = 0; init_msg[i] != '\0'; i++)
        ring_push(init_msg[i]);

    pr_info("seraserver_ringbuf: modul B3 dimuat (/dev/%s) - Token: %s\n", DEVICE_NAME, GROUP_TOKEN);
    return 0;
}

static void __exit sera_exit(void) {
    device_destroy(sera_class, dev_num);
    class_destroy(sera_class);
    cdev_del(&sera_cdev);
    unregister_chrdev_region(dev_num, 1);
    pr_info("seraserver_ringbuf: modul B3 dilepas - Token: %s\n", GROUP_TOKEN);
}

module_init(sera_init);
module_exit(sera_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kelompok 2 - IK25C (SeraServer OS)");
MODULE_DESCRIPTION("Driver Character Device Ring Buffer Log (Spesifikasi B3)");
