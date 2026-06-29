/* 
 * Function: weblogin_asp 
 * Address: 0x41573c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x4135d0(mem_free) 
 */

void weblogin_asp(undefined4 param_1)

{
  undefined4 *puVar1;
  undefined **ppuVar2;
  undefined **ppuVar3;
  undefined4 local_218;
  undefined4 local_214;
  undefined4 local_210;
  undefined4 local_20c;
  undefined4 local_208;
  undefined1 local_204;
  
  ppuVar2 = (undefined **)user_login_list;
  if ((undefined **)user_login_list != &user_login_list) {
    do {
      puVar1 = (undefined4 *)ppuVar2[1];
      ppuVar3 = (undefined **)*ppuVar2;
      *puVar1 = ppuVar3;
      ppuVar3[1] = (undefined *)puVar1;
      *ppuVar2 = (undefined *)0x100100;
      ppuVar2[1] = &DAT_00200200;
      mem_free(ppuVar2);
      ppuVar2 = ppuVar3;
    } while (ppuVar3 != &user_login_list);
  }
  user_login_num = 0;
  nvram_set("jhluser_login"," ");
  jhl_parm_commit();
  local_218 = 0x6572227b;
  local_214 = 0x303a2274;
  local_20c = 0x223a2267;
  local_204 = 0;
  local_210 = 0x736d222c;
  local_208 = 0x7d226b6f;
  httpd_cgi_ret(param_1,&local_218,0x14,4);
  return;
}

