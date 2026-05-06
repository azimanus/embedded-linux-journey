    #include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

#define DEVICE_NAME "mychardev"
#define BUF_LEN 128

static int major;
static char message[BUF_LEN] = "Hello from my first driver\n";

static int my_open(struct inode *inode, struct file *file)
{
    pr_info("mychardev: open called\n");
    pr_info("mychardev: device opened by user\n");
    return 0;
}

static int my_release(struct inode *inode, struct file *file)
{
    pr_info("mychardev: release called\n");
    return 0;
}

static ssize_t my_read(struct file *file, char __user *buf, size_t len, loff_t *offset)
{
    size_t msg_len = strlen(message);

    if (*offset >= msg_len)
        return 0;

    if (len > msg_len - *offset)
        len = msg_len - *offset;

    if (copy_to_user(buf, message + *offset, len))
        return -EFAULT;

    *offset += len;
    pr_info("mychardev: read called\n");
    return len;
}

static ssize_t my_write(struct file *file, const char __user *buf, size_t len, loff_t *offset)
{
    if (len >= BUF_LEN)
        len = BUF_LEN - 1;

    if (copy_from_user(message, buf, len))
        return -EFAULT;

    message[len] = '\0';
    pr_info("mychardev: write called, received: %s\n", message);
    return len;
}

static struct file_operations fops = {
    .owner = THIS_MODULE,
    .open = my_open,
    .read = my_read,
    .write = my_write,
    .release = my_release,
};

static int __init my_init(void)
{
    major = register_chrdev(0, DEVICE_NAME, &fops);
    if (major < 0) {
        pr_err("mychardev: failed to register char device\n");
        return major;
    }

    pr_info("mychardev: registered with major number %d\n", major);
    pr_info("mychardev: create device with:\n");
    pr_info("mknod /dev/%s c %d 0\n", DEVICE_NAME, major);
    pr_info("chmod 666 /dev/%s\n", DEVICE_NAME);

    return 0;
}

static void __exit my_exit(void)
{
    unregister_chrdev(major, DEVICE_NAME);
    pr_info("mychardev: unregistered\n");
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Imane");
MODULE_DESCRIPTION("Simple character device driver");