#include <common.h>

#if (CONFIG_COMMANDS & CFG_CMD_NAND) && !defined(CFG_NAND_LEGACY)

#include <nand.h>
#include <s3c2410.h>

static void s3c2440_hwcontrol(struct mtd_info *mtd, int cmd)
{
    S3C2440_NAND * const s3c2440_nand = S3C2440_GetBase_NAND();
    struct nand_chip *chip = mtd->priv;

    switch (cmd)
    {
    case NAND_CTL_SETNCE:
    case NAND_CTL_CLRNCE:
        break;
    case NAND_CTL_SETCLE:
        chip->IO_ADDR_W = (void*)&s3c2440_nand->NFCMD;
        break;
    case NAND_CTL_SETALE:
        chip->IO_ADDR_W = (void*)&s3c2440_nand->NFADDR;
        break;
    default:
        chip->IO_ADDR_W = (void*)&s3c2440_nand->NFDATA;        
        break;
    }
}

static void	s3c2440_select_chip(struct mtd_info *mtd, int chip)
{
    S3C2440_NAND * const s3c2440_nand = S3C2440_GetBase_NAND();

    if (chip == -1) {
        s3c2440_nand->NFCONT |= (1 << 1);
    } else {
        s3c2440_nand->NFCONT &= ~(1 << 1);
    }
}

static int s3c2440_dev_ready(struct mtd_info *mtd)
{
    S3C2440_NAND * const s3c2440_nand = S3C2440_GetBase_NAND();

    return (s3c2440_nand->NFSTAT & (1 << 0));
}

void s3c2440_nand_flash_ctrler_init(void)
{
    S3C2440_NAND * const s3c2440_nand = S3C2440_GetBase_NAND();

    // [0] config nand flash timing
    s3c2440_nand->NFCONF = (0 << 12) | (1 << 8) | (0 << 4);

    // [1] enable nand flash controller
    s3c2440_nand->NFCONT = (1 << 4) |  (0 << 1) | (1 << 0);
}

void board_nand_init(struct nand_chip *chip)
{
    S3C2440_NAND * const s3c2440_nand = S3C2440_GetBase_NAND();

    s3c2440_nand_flash_ctrler_init();

    chip->IO_ADDR_R = (void*)&s3c2440_nand->NFDATA;
    chip->IO_ADDR_W = (void*)&s3c2440_nand->NFDATA;
    chip->options = 0; // width = 8bit;
    chip->eccmode = NAND_ECC_SOFT;

    chip->hwcontrol = s3c2440_hwcontrol;
    chip->select_chip = s3c2440_select_chip;
    chip->dev_ready = s3c2440_dev_ready;
}

#endif