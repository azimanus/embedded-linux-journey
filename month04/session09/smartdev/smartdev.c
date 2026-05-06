// smartdev.c
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/ioctl.h>



#define DEVICE_NAME "smartdev"
#define BUF_LEN 256


#define SMARTDEV_IOC_MAGIC 's'

#define SMARTDEV_CLEAR     _IO(SMARTDEV_IOC_MAGIC, 1)
#define SMARTDEV_GET_LEN   _IOR(SMARTDEV_IOC_MAGIC, 2, int)
#define SMARTDEV_DEBUG_ON  _IO(SMARTDEV_IOC_MAGIC, 3)
#define SMARTDEV_DEBUG_OFF _IO(SMARTDEV_IOC_MAGIC, 4)

static int major;
static char device_buffer[BUF_LEN];
static size_t buffer_size = 0;
static int debug_enabled = 0;

static int smart_open(struct inode *inode, struct file *file)
{
    pr_info("smartdev: device opened\n");
    return 0;
}

static ssize_t smart_read(struct file *file, char __user *buf, size_t count, loff_t *offset)
{
    if (*offset >= buffer_size) {
        return 0; // EOF
    }

    if (count > buffer_size - *offset) {
        count = buffer_size - *offset;
    }

    if (copy_to_user(buf, device_buffer + *offset, count)) {
        return -EFAULT;
    }

    *offset += count;
    pr_info("smartdev: read %zu bytes\n", count);
    return count;
}

static ssize_t smart_write(struct file *file, const char __user *buf, size_t len, loff_t *offset)
{
    size_t space_left;
    size_t bytes_to_copy;

    if (*offset >= BUF_LEN)
        return -ENOSPC;

    space_left = BUF_LEN - *offset;

    bytes_to_copy = len;
    if (bytes_to_copy > space_left)
        bytes_to_copy = space_left;

    if (copy_from_user(device_buffer + *offset, buf, bytes_to_copy))
        return -EFAULT;

    *offset += bytes_to_copy;

    if (*offset > buffer_size)
        buffer_size = *offset;

    pr_info("smartdev: write called, wrote %zu bytes, buffer_size=%zu\n",
            bytes_to_copy, buffer_size);

    return bytes_to_copy;
}


static int smart_release(struct inode *inode, struct file *file)
{
    pr_info("smartdev: device closed\n");
    return 0;
}

static long smart_ioctl(struct file *file, unsigned int cmd, unsigned long arg);

static struct file_operations smart_fops = {
    .owner = THIS_MODULE,
    .open = smart_open,
    .read = smart_read,
    .write = smart_write,
    .release = smart_release,
    .unlocked_ioctl = smart_ioctl,
};

static int __init smart_init(void)
{
    major = register_chrdev(0, DEVICE_NAME, &smart_fops);

    if (major < 0) {
        pr_err("smartdev: failed to register device\n");
        return major;
    }

    pr_info("smartdev: registered with major number %d\n", major);
    return 0;
}

static void __exit smart_exit(void)
{
    unregister_chrdev(major, DEVICE_NAME);
    pr_info("smartdev: unregistered\n");
}

static long smart_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    int len;

    switch (cmd) {
    case SMARTDEV_CLEAR:
        memset(device_buffer, 0, BUF_LEN);
        buffer_size = 0;
        pr_info("smartdev: buffer cleared\n");
        break;

    case SMARTDEV_GET_LEN:
        len = buffer_size;
        if (copy_to_user((int __user *)arg, &len, sizeof(len)))
            return -EFAULT;
        break;

    case SMARTDEV_DEBUG_ON:
        debug_enabled = 1;
        pr_info("smartdev: debug enabled\n");
        break;

    case SMARTDEV_DEBUG_OFF:
        debug_enabled = 0;
        pr_info("smartdev: debug disabled\n");
        break;

    default:
        return -EINVAL;
    }

    return 0;
}

module_init(smart_init);
module_exit(smart_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Imane");
MODULE_DESCRIPTION("Smart character device driver with ioctl support");