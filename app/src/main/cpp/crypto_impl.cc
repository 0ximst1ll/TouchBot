//
// Created by Developer on 2020-03-07.
//

#include <string>
#include <jni.h>
#include <utils.h>
#include "lua.hpp"
#include "crypto_impl.h"
#include "crypto/base64.h"
#include "crypto/zzaes.h"
#include "utils/logging.h"

using std::string;


namespace tbot {

    int CryptoImpl::aesEcb128Encrypt(lua_State *L) {
        size_t cipher_buf_len;
        size_t plain_len;
        if (lua_gettop(L) != 2) {
            return 0;
        }
        const char *plain_buf = lua_tolstring(L, 1, &plain_len);
        const char *key = lua_tolstring(L, 2, 0);

        LOGD("palin_buf: %s", plain_buf);

        if(plain_buf == nullptr || plain_len == 0){
            LOGD("aesEcb128Encrypt plain_buf is null");
            return 0;
        }

        //这里先设定好长度
        cipher_buf_len = plain_len + 1024;
//            if ((strlen(input_string) + 1) % 16 == 0) {
//                    len = strlen(input_string) + 1;
//            } else {
//                    len = ((strlen(input_string) + 1) / 16 + 1) * 16;
//            }

        char* cipher_buf = (char*)malloc(sizeof(char) * cipher_buf_len);
        memset(cipher_buf, cipher_buf_len, 0);

        //bool tfcc_aes_ecb128_encrypt(const void* symm_key, const void* plain, size_t plain_len, char* cipher_buf, size_t* cipher_buf_len);
        tfcc_aes_ecb128_encrypt(key, plain_buf, strlen(plain_buf), cipher_buf, &cipher_buf_len);

        if(cipher_buf_len <= 0){
            LOGD("aesEcb128Encrypt failed");
        }

        lua_pushlstring(L, cipher_buf, cipher_buf_len);

        free(cipher_buf);
        return 1;
    }


    int CryptoImpl::aesEcb128Decrypt(lua_State *L) {
        if (lua_gettop(L) != 2) {
            return 0;
        }
        size_t cipher_len;

        const char *cipher_buf = lua_tolstring(L, 1, &cipher_len);
        const char *key = lua_tolstring(L, 2, 0);

        if(cipher_buf == nullptr || cipher_len == 0){
            LOGD("aesEcb128Decrypt cipher_buf is null");
            return 0;
        }


        size_t plain_len = cipher_len + 1024;

        char* plain_buf = (char*)malloc(sizeof(char) * plain_len);
        memset(plain_buf, 0, plain_len);

        //tfcc_aes_ecb128_decrypt(const void* symm_key, const void* cipher, size_t cipher_len, char* plain_buf, size_t* plain_buf_len)

        tfcc_aes_ecb128_decrypt(key, cipher_buf, cipher_len, plain_buf, &plain_len);

        if(plain_len <= 0){
            LOGD("aesEcb128Decrypt failed");
        }

        LOGD("plain_buf: %s", plain_buf);

        lua_pushlstring(L, plain_buf, plain_len);

        free(plain_buf);
        return 1;
    }

    int CryptoImpl::base64Encode(lua_State *L) {
        if (lua_gettop(L) != 1) {
            return 0;
        }
        size_t len;
        const char *text = luaL_checklstring(L, 1, &len);

        if(text == nullptr || len == 0){
            LOGD("base64Encode text is null");
            return 0;
        }

        char* out = (char*)malloc(BASE64_ENCODE_OUT_SIZE(len));

        int out_len = base64_encode((const unsigned char*)text, len, out);

        lua_pushlstring(L, out, out_len);

        free(out);
        return 1;
    }


    int CryptoImpl::base64Decode(lua_State *L) {
        if (lua_gettop(L) != 1) {
            return 0;
        }
        size_t len;
        const char *text = lua_tolstring(L, 1, &len);

        if(text == nullptr || len == 0){
            LOGD("base64Decode text is null");
            return 0;
        }

        char* out = (char*)malloc(BASE64_DECODE_OUT_SIZE(len));

        int out_len = base64_encode((const unsigned char*)text, len, out);

        lua_pushlstring(L, out, out_len);

        free(out);

        return 1;
    }

}
