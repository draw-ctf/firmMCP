/* 
 * Function: tg_url_get 
 * Address: 0x4266b4 
 * Callers: 0x4267a8(rd_data) 
 * Callees:  
 */

int tg_url_get(char *param_1,size_t param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 local_218;
  undefined4 local_214;
  int local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined4 local_204;
  undefined1 auStack_200 [488];
  
  memset(&local_218,0,0x200);
  local_218 = 0x1b;
  local_20c = 3;
  local_214 = 0xb8;
  local_208 = param_3;
  local_204 = param_4;
  iVar1 = jianhl_order_opt_fun(&local_218,0xb8);
  iVar2 = 0;
  if (iVar1 == 0) {
    if (local_210 == 0) {
      iVar2 = snprintf(param_1,param_2,"%s",auStack_200);
      if ((int)param_2 <= iVar2) {
        iVar2 = param_2 - 1;
      }
    }
  }
  return iVar2;
}

