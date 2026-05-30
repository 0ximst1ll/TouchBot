#ifndef ZZSECURITY_PURE_C_PROJECT_ZZAES_H_
#define ZZSECURITY_PURE_C_PROJECT_ZZAES_H_

#include <stdint.h>
#include <stdbool.h>

#ifdef  __cplusplus
extern "C" {
#endif

    //! @brief : tfcc_aes_ecb_encrypt 实现 AES_ECB_128 加密。采用PKCS7补齐：长度是16字节的整数倍时，补16字节，否则补满16字节，补充的数值为补充长度
    //! @param[IN] const void * symm_key - 16字节长的AES对称秘钥
    //! @param[IN] const void * plain - 
    //! @param[IN] size_t plain_len - 
    //! @param[IN] char * cipher_buf - 容量空间至少为 ： plain_len + 16
    //! @param[IN,OUT] size_t * cipher_buf_len - 输入至少为 plain_len + 16，输出为实际加密长度。
    //! @return bool - 
    bool tfcc_aes_ecb128_encrypt(const void* symm_key, const void* plain, size_t plain_len, char* cipher_buf, size_t* cipher_buf_len);

    //! @brief : tfcc_aes_ecb128_decrypt 
    //! @param[IN] const void * symm_key - 16字节长的AES对称秘钥
    //! @param[IN] const void * cipher - 
    //! @param[IN] size_t cipher_len - 
    //! @param[IN] char * plain_buf - 容量空间至少为 cipher_len
    //! @param[IN,OUT] size_t * plain_buf_len - 
    //! @return bool - 
    bool tfcc_aes_ecb128_decrypt(const void* symm_key, const void* cipher, size_t cipher_len, char* plain_buf, size_t* plain_buf_len);

#ifdef  __cplusplus
}
#endif

#ifdef  __cplusplus
#include <string>

namespace tfcc
{
    inline std::string aes_ecb128_encrypt(const void* symm_key, const void* plain, size_t plain_len)
    {
        size_t cipher_len = plain_len + 16;
        std::string cipher;
        cipher.resize(cipher_len);
        bool r = tfcc_aes_ecb128_encrypt(symm_key, plain, plain_len, &cipher[0], &cipher_len);
        if (r && cipher_len <= cipher.size())
        {
            cipher.resize(cipher_len);
            return cipher;
        }

        return "";
    }

    inline std::string aes_ecb128_decrypt(const void* symm_key, const void* cipher, size_t cipher_len)
    {
        size_t plain_len = cipher_len;
        std::string plain;
        plain.resize(plain_len);
        bool r = tfcc_aes_ecb128_decrypt(symm_key, cipher, cipher_len, &plain[0], &plain_len);
        if (r && plain_len <= plain.size())
        {
            plain.resize(plain_len);
            return plain;
        }

        return "";
    }
}

#endif

#endif

