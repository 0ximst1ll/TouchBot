//
// Created by Developer on 2020-03-23.
//

#ifndef TOUCHBOT_TBS_LOADER_H
#define TOUCHBOT_TBS_LOADER_H

#include <lua.hpp>

#define luaL_doTBfile(L, fn) \
	(luaL_loadTBfile(L, fn) || lua_pcall(L, 0, LUA_MULTRET, 0))

int searcher_TBLua(lua_State *L);

void insert_tbs_searcher(lua_State * m_state, lua_CFunction func);

int luaL_loadTBfile(lua_State * L, const char* filename);

#endif //TOUCHBOT_TBS_LOADER_H
