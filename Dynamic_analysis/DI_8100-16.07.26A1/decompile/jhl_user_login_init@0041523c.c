/* 
 * Function: jhl_user_login_init 
 * Address: 0x41523c 
 * Callers: 0x415564(jhl_user_login_add) 
 * Callees: 0x413330(mem_malloc) 
 */

undefined4 jhl_user_login_init(void)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  char acStack_19060 [102400];
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  
  pcVar1 = (char *)nvram_get("jhluser_login");
  if (pcVar1 == (char *)0x0) {
    pcVar1 = " ";
  }
  if (*pcVar1 == '\0') {
    pcVar1 = " ";
  }
  strncpy(acStack_19060,pcVar1,0x19000);
  pcVar1 = acStack_19060;
  while( true ) {
    if (acStack_19060[0] == '\0') {
      user_login_init = 1;
      return 0;
    }
    pcVar2 = strchr(pcVar1,0x3c);
    if (pcVar2 != (char *)0x0) {
      *pcVar2 = '\0';
      pcVar2 = pcVar2 + 1;
    }
    iVar3 = split_string(pcVar1,0x7c,&local_60,3);
    if (iVar3 == 3) {
      uVar4 = J_atohx16(local_60);
      uVar5 = J_atohx16(local_5c);
      uVar6 = J_atohx16(local_58);
      puVar7 = (undefined4 *)mem_malloc(0x14);
      if (puVar7 != (undefined4 *)0x0) {
        puVar7[2] = uVar4;
        user_login_num = user_login_num + 1;
        puVar7[3] = uVar5;
        puVar7[4] = uVar6;
        *puVar7 = user_login_list;
        *(undefined4 **)(user_login_list + 4) = puVar7;
        user_login_list = (undefined *)puVar7;
        puVar7[1] = &user_login_list;
      }
    }
    if (pcVar2 == (char *)0x0) break;
    acStack_19060[0] = *pcVar2;
    pcVar1 = pcVar2;
  }
  user_login_init = 1;
  return 0;
}

