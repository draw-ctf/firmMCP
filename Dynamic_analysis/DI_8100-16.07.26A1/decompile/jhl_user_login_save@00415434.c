/* 
 * Function: jhl_user_login_save 
 * Address: 0x415434 
 * Callers: 0x415564(jhl_user_login_add) 
 * Callees:  
 */

undefined4 jhl_user_login_save(void)

{
  int iVar1;
  char *__s;
  undefined **ppuVar2;
  undefined **ppuVar3;
  int iVar4;
  char acStack_19038 [102408];
  
  memset(acStack_19038,0,0x19000);
  iVar4 = 0;
  __s = acStack_19038;
  ppuVar2 = (undefined **)user_login_list;
  if ((undefined **)user_login_list != &user_login_list) {
    do {
      ppuVar3 = (undefined **)*ppuVar2;
      iVar1 = sprintf(__s,"%x|%x|%x<",ppuVar2[2],ppuVar2[3],ppuVar2[4]);
      iVar4 = iVar4 + iVar1;
      if (0x18fe0 < iVar4) break;
      __s = acStack_19038 + iVar4;
      ppuVar2 = ppuVar3;
    } while (ppuVar3 != &user_login_list);
  }
  nvram_set("jhluser_login",acStack_19038);
  jhl_parm_commit_real();
  return 0;
}

