//
// Created by Developer on 2020-03-23.
// 自定义lua loader
//


#include <stdlib.h>
#include <logging.h>
#include <string.h>
#include <utils.h>
#include "tbs_loader.h"
#include "crypto/rc4.h"

const char* rc4_key = "MO9KWSPpntpxB8Lr";
#define TBS_SIGNATURE   "\x1bTbs"
#define LUA_SIGNATURE	"\x1bLua"

static int readable (const char *filename) {
    FILE *f = fopen(filename, "r");  /* try to open file */
    if (f == NULL) return 0;  /* open failed */
    fclose(f);
    return 1;
}

static const char *pushnexttemplate (lua_State *L, const char *path) {
    const char *l;
    while (*path == *LUA_PATH_SEP) path++;  /* skip separators */
    if (*path == '\0') return NULL;  /* no more templates */
    l = strchr(path, *LUA_PATH_SEP);  /* find next separator */
    if (l == NULL) l = path + strlen(path);
    lua_pushlstring(L, path, l - path);  /* template */
    return l;
}

static const char *searchpath (lua_State *L, const char *name,
                                             const char *path,
                                             const char *sep,
                                             const char *dirsep) {
  luaL_Buffer msg;  /* to build error message */
  luaL_buffinit(L, &msg);
  if (*sep != '\0')  /* non-empty separator? */
    name = luaL_gsub(L, name, sep, dirsep);  /* replace it by 'dirsep' */
  while ((path = pushnexttemplate(L, path)) != NULL) {
    const char *filename = luaL_gsub(L, lua_tostring(L, -1),
                                     LUA_PATH_MARK, name);
    lua_remove(L, -2);  /* remove path template */
    if (readable(filename))  /* does file exist and is readable? */
      return filename;  /* return that file name */
    lua_pushfstring(L, "\n\tno file '%s'", filename);
    lua_remove(L, -2);  /* remove file name */
    luaL_addvalue(&msg);  /* concatenate error msg. entry */
  }
  luaL_pushresult(&msg);  /* create error message */
  return NULL;  /* not found */
}

static const char *findfile (lua_State *L, const char *name,
                                           const char *pname,
                                           const char *dirsep) {
  const char *path;
  //lua_getfield(L, lua_upvalueindex(1), pname);
  lua_getglobal( L, "package" );
  lua_getfield( L, -1, "path" ); // get field "path" from table at top of stack (-1)

    path = lua_tostring(L, -1);
  if (path == NULL)
    luaL_error(L, "'package.%s' must be a string", pname);
  return searchpath(L, name, path, ".", dirsep);
}

static int checkload (lua_State *L, int stat, const char *filename) {
    if (stat) {  /* module loaded successfully? */
        lua_pushstring(L, filename);  /* will be 2nd argument to module */
        return 2;  /* return open function and file name */
    }
    else
        return luaL_error(L, "error loading module '%s' from file '%s':\n\t%s",
                          lua_tostring(L, 1), filename, lua_tostring(L, -1));
}

/**
 * Search in the list of pure lua modules.
 *
 * If the module is found, the source code is compiled and the compiled chunk
 * is placed on the lua stack, followed by the module name (as a string).
 */
int searcher_TBLua(lua_State *L){
    const char *filename;
    const char *name = luaL_checkstring(L, 1);
    filename = findfile(L, name, "path", LUA_DIRSEP);
    if (filename == NULL) return 1;  /* module not found in this path */
    return checkload(L, (luaL_loadTBfile(L, filename) == LUA_OK), filename);

}

//TODO 详解
void insert_tbs_searcher(lua_State * L, lua_CFunction func){
    //static const lua_CFunction searchers[] =
    //    {searcher_preload, searcher_Lua, searcher_C, searcher_Croot, NULL};
    if (!func)return;
    // stackcontent after the invoking of the function
    // getloader table（获得lua预加载好的package这个table，并将这个table压桟）
    lua_getglobal(L, "package"); /* L: package */
    // 获得package这个table里面的loaders元素，并将其压桟，这个loaders也是一个table，table里的元素全是方法
    lua_getfield(L, -1, "searchers"); /* L: package, loaders */
    // insertloader into index 2（将自己的loader方法压桟）
    lua_pushcfunction(L,func); /* L: package, loaders, func */
    // 遍历loaders这个table，将其下标为2的元素替换为自己的loader方法
    for (int i= luaL_len(L, -2) + 1; i > 2; --i)
    {
        lua_rawgeti(L,-2, i - 1); /* L: package, loaders, func, function */
        //we call lua_rawgeti, so the loader table now is at -3
        lua_rawseti(L,-3, i); /* L: package, loaders, func */
    }
    lua_rawseti(L,-2, 2); /* L: package, loaders */
    // setloaders into package
    lua_setfield(L,-2, "searchers"); /* L: package */
    lua_pop(L,1);

//    lua_register(L, "tbs_loader", func);
//
////  str += "table.insert(package.loaders,   2, my_loader) \n";   // Older than lua v5.2
//    const char* loader_str = "table.insert(package.searchers, 2, tbs_loader) \n";
//
//    luaL_dostring(L, loader_str);
}

static int errfile (lua_State *L, const char *what, int fnameindex) {
    const char *serr = strerror(errno);
    const char *filename = lua_tostring(L, fnameindex) + 1;
    lua_pushfstring(L, "cannot %s %s: %s", what, filename, serr);
    lua_remove(L, fnameindex);
    return LUA_ERRFILE;
}

//TODO 错误处理 luaL_loadfilex
int luaL_loadTBfile(lua_State * L, const char* filename){
    char* buffer;
    long size = 0;
    int fnameindex = lua_gettop(L) + 1;

    lua_pushfstring(L, "@%s", filename);

    FILE* fp = fopen(filename, "r");
    if(fp == NULL){
        return errfile(L, "open", fnameindex);;
    }
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    rewind(fp);

    buffer = (char*)malloc(sizeof(char) * size);

    if(size > fread(buffer, 1, size, fp)){
        fclose(fp);
        lua_settop(L, fnameindex);  /* ignore results from 'lua_load' */
        return errfile(L, "read", fnameindex);
    }

    int status;
    //如果是加密的脚本
    if(strncmp(buffer, TBS_SIGNATURE, 4) == 0){
        rc4_crypt((uint8_t*)(buffer+4), size - 4, rc4_key);
        //memcpy(buffer, LUA_SIGNATURE, 4);
        status = luaL_loadbuffer(L, buffer + 4, size - 4, filename);
    }else{
        status = luaL_loadbuffer(L, buffer, size, filename);
    }

    fclose(fp);
    lua_remove(L, fnameindex);
    return status;
}
