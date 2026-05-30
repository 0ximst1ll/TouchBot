

#include <string.h>

#include "zzaes.h"
#include "aes.h"


//TODO 适配128 192 256
/** SDK精简版单独实现AES_ECB_128加密
    格式说明：
    采用PKCS7补齐：长度是16字节的整数倍时，补16字节，否则补满16字节，补充的数值为补充长度
    加密单位：16字节
    不支持iv

    cipher_buf 的容量至少为 ： plain_len - plain_len % AES_ECB128_SIZE
*/
#define AES_ECB128_SIZE  16
bool tfcc_aes_ecb128_encrypt(const void* symm_key, const void* plain, size_t plain_len, char* cipher_buf, size_t* cipher_buf_len)
{
    uint8_t	padding[AES_ECB128_SIZE] = {0};
    AES_KEY aes_key;
    const uint8_t* src = (const uint8_t*)plain;
    uint8_t* enc = (uint8_t*)cipher_buf;

    size_t align_size = plain_len - plain_len % AES_ECB128_SIZE;
    size_t idx;

    // paddding
    size_t left_size; // 按块加密完后，剩下的不足一个整数据块的长度
    char  pad_val;

    if (*cipher_buf_len < plain_len + (AES_ECB128_SIZE - plain_len % AES_ECB128_SIZE))
    {
        return false;
    }

    // 初始化密钥
    AES_set_encrypt_key((const unsigned char *)symm_key, AES_ECB128_SIZE * 8, &aes_key);

    for (idx = 0; idx < align_size; idx += AES_ECB128_SIZE)
    {
        AES_encrypt(src, enc, &aes_key);
        src += AES_ECB128_SIZE;
        enc += AES_ECB128_SIZE;
    }

    // padding 补齐
    left_size = plain_len - align_size;
    pad_val = (char)(AES_ECB128_SIZE - left_size);
    memcpy(padding, src, left_size);
    memset(padding + left_size, pad_val, AES_ECB128_SIZE - left_size);

    AES_encrypt(padding, enc, &aes_key);

    *cipher_buf_len = plain_len + (AES_ECB128_SIZE - plain_len % 16);
    
    return true;
}

bool tfcc_aes_ecb128_decrypt(const void* symm_key, const void* cipher, size_t cipher_len, char* plain_buf, size_t* plain_buf_len)
{
    AES_KEY aes_key;
    uint8_t* enc = (uint8_t*)cipher;
    uint8_t* dec = (uint8_t*)plain_buf;
    size_t idx;

    if (*plain_buf_len < cipher_len)
    {
        return false;
    }

    AES_set_decrypt_key((const unsigned char*)symm_key, AES_ECB128_SIZE * 8, &aes_key);
    

    for (idx = 0; idx < cipher_len; idx += AES_ECB128_SIZE)
    {
        AES_decrypt(enc, dec, &aes_key);
        enc += AES_ECB128_SIZE;
        dec += AES_ECB128_SIZE;
    }

    // 去除padding
    char pad_val = *(dec - 1);
    if (pad_val == 0 || pad_val >16)
    {
        return false;
    }

    *plain_buf_len = cipher_len - pad_val;
    return true;
}

