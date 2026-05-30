//
// Created by Developer on 2020-03-07.
//

#ifndef TOUCHBOT_CRYPTO_IMPL_H
#define TOUCHBOT_CRYPTO_IMPL_H


namespace tbot{
    class CryptoImpl{
    public:
        static int aesEcb128Encrypt(lua_State *L);
        static int aesEcb128Decrypt(lua_State *L);

        static int base64Encode(lua_State *L);
        static int base64Decode(lua_State *L);
    };
}

#endif //TOUCHBOT_CRYPTO_IMPL_H
