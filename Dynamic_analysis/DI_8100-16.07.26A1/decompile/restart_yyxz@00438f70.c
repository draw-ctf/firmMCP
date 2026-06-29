/* 
 * Function: restart_yyxz 
 * Address: 0x438f70 
 * Callers: 0x4391b4(yyxz_dlink_asp), 0x439a18(ip_group_asp) 
 * Callees:  
 */

void restart_yyxz(void)

{
  char *pcVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  char local_1808 [5000];
  undefined1 auStack_480 [1024];
  undefined4 local_80;
  char *local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined *local_60 [6];
  undefined *local_48;
  undefined4 local_44;
  undefined *local_40;
  undefined4 local_3c;
  undefined1 *local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  local_60[0] = PTR_s_yyxz_chat_005d4848;
  local_44 = DAT_005d4844;
  local_60[2] = PTR_s_yyxz_video_005d4850;
  local_60[3] = PTR_s_yyxz_proxy_005d4854;
  local_48 = PTR_s_yyxz_clean_sh_005d4840;
  local_60[4] = (undefined *)DAT_005d4858;
  local_60[1] = PTR_s_yyxz_p2p_005d484c;
  _eval(&local_48,0,0,0);
  iVar4 = 0;
  if (local_60[0] != (undefined *)0x0) {
    iVar3 = 0;
    do {
      pcVar1 = (char *)nvram_get(*(undefined4 *)((int)local_60 + iVar3));
      if (pcVar1 == (char *)0x0) {
        pcVar1 = "";
      }
      if ((*pcVar1 != '\0') && (strncpy(local_1808,pcVar1,5000), local_1808[0] != '\0')) {
        puVar5 = PTR_s_yyxz_add_sh_005cfacc;
        pcVar1 = local_1808;
        do {
          pcVar2 = strchr(pcVar1,0x3c);
          if (pcVar2 != (char *)0x0) {
            *pcVar2 = '\0';
            pcVar2 = pcVar2 + 1;
          }
          iVar3 = split_string(pcVar1,0x7c,&local_80,5);
          if ((iVar3 == 5) && (iVar3 = strcmp(local_7c,"ON"), iVar3 == 0)) {
            iVar3 = get_ip_group(local_78,auStack_480,0x400);
            if (iVar3 == 0) {
              local_3c = local_80;
              local_34 = local_74;
              local_30 = local_70;
              local_2c = 0;
              local_40 = puVar5;
              local_38 = auStack_480;
              _eval(&local_40,0,0,0);
            }
          }
        } while ((pcVar2 != (char *)0x0) && (pcVar1 = pcVar2, *pcVar2 != '\0'));
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar4 * 4;
    } while (local_60[iVar4] != (undefined *)0x0);
  }
  return;
}

