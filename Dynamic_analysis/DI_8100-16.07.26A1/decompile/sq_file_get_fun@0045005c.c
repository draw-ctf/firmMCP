/* 
 * Function: sq_file_get_fun 
 * Address: 0x45005c 
 * Callers: 0x450718(sq_data) 
 * Callees:  
 */

int sq_file_get_fun(char *param_1)

{
  int iVar1;
  undefined4 uVar2;
  char *__format;
  undefined *puVar3;
  undefined4 local_410;
  undefined4 local_40c;
  undefined4 local_404;
  int local_3fc;
  undefined4 local_3d4;
  uint local_3d0;
  undefined1 auStack_3b0 [96];
  undefined4 local_350;
  undefined1 auStack_32f [20];
  undefined1 auStack_31b [16];
  undefined1 auStack_30b [763];
  
  memset(&local_410,0,0x400);
  local_410 = 6;
  local_404 = 1;
  local_40c = 0x110;
  iVar1 = jianhl_order_opt_fun(&local_410,0x110);
  if ((iVar1 == 0) && (uVar2 = sq_file_get_max_wan(), local_3fc != 0)) {
    __format = 
    "{\"xlh\":\"%s\",\"jb_s\":\"0\",\"jb\":\"%s\",\"dtime\":%u,\"state\":%u,\"hi_num\":%u,\"wan_num\":%d,\"sid_pre\":\"%s\",\"sid_mid\":\"%s\",\"sid_end\":\"%s\"}"
    ;
    puVar3 = &DAT_00585e54;
    if (local_3d0 != 0x28) {
      __format = 
      "{\"xlh\":\"%s\",\"jb_s\":\"1\",\"jb\":\"%u\",\"dtime\":%u,\"state\":%u,\"hi_num\":%u,\"wan_num\":%d,\"sid_pre\":\"%s\",\"sid_mid\":\"%s\",\"sid_end\":\"%s\"}"
      ;
      puVar3 = (undefined *)(local_3d0 / 10);
    }
    iVar1 = sprintf(param_1,__format,auStack_3b0,puVar3,local_3d4,local_3fc,local_350,uVar2,
                    auStack_32f,auStack_31b,auStack_30b);
    return iVar1;
  }
  builtin_strncpy(param_1,"{ }",4);
  return 3;
}

