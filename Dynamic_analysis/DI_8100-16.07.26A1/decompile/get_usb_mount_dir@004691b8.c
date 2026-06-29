/* 
 * Function: get_usb_mount_dir 
 * Address: 0x4691b8 
 * Callers: 0x469444(FUN_00469444) 
 * Callees:  
 */

undefined4 get_usb_mount_dir(void *param_1,size_t param_2)

{
  FILE *__stream;
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  char acStack_360 [8];
  byte local_358;
  undefined4 local_260;
  undefined4 local_25c;
  undefined4 local_258;
  undefined4 local_254;
  undefined4 local_250;
  undefined4 local_24c;
  char acStack_248 [8];
  byte local_240;
  undefined4 local_148;
  undefined4 local_144;
  undefined2 local_140;
  undefined1 auStack_138 [256];
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30 [2];
  
  memset(acStack_360,0,0x100);
  local_260 = 0;
  local_25c = 0;
  local_258 = 0;
  local_254 = 0;
  local_250 = 0;
  local_24c = 0;
  memset(acStack_248,0,0x100);
  local_148 = 0;
  local_144 = 0;
  local_140 = 0;
  memset(auStack_138,0,0x100);
  local_30[0] = 0;
  local_38 = 0;
  local_34 = 0;
  jhl_system("df > /tmp/df_file");
  iVar2 = 0;
  uVar3 = 0;
  __stream = fopen("/tmp/df_file","r");
  if (__stream != (FILE *)0x0) {
    fgets(acStack_360,0x100,__stream);
    memset(acStack_360,0,0x100);
    while( true ) {
      pcVar1 = fgets(acStack_360,0x100,__stream);
      if (pcVar1 == (char *)0x0) break;
      pcVar1 = strstr(acStack_360,"/dev");
      if ((pcVar1 != (char *)0x0) && ((iVar2 = iVar2 + 1, iVar2 == 1 || (local_358 < local_240)))) {
        memset(acStack_248,0,0x100);
        strcpy(acStack_248,acStack_360);
      }
      memset(acStack_360,0,0x100);
    }
    fclose(__stream);
    if (0 < iVar2) {
      sscanf(acStack_248,"%s %lu %lu %lu %s %s",&local_260,local_30,&local_38,&local_34,&local_148,
             auStack_138);
      uVar3 = 1;
    }
  }
  memcpy(param_1,auStack_138,param_2);
  return uVar3;
}

