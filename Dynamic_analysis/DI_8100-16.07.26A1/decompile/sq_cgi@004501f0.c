/* 
 * Function: sq_cgi 
 * Address: 0x4501f0 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x42c770(find_file_head), 0x42c7c8(find_file_end) 
 */

void sq_cgi(int param_1)

{
  char *__s;
  size_t sVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  size_t __n;
  int iVar5;
  char *pcVar6;
  undefined4 local_458;
  undefined4 local_454;
  undefined1 auStack_58 [8];
  undefined1 auStack_50 [48];
  
  iVar4 = *(int *)(param_1 + 0x19220);
  pcVar6 = "Error reading file";
  __s = (char *)find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar4);
  if (__s != (char *)0x0) {
    iVar4 = find_file_end(param_1,__s,iVar4 - ((int)__s - *(int *)(param_1 + 0x192a8)));
    if (iVar4 != 0) {
      sVar1 = strlen(__s);
      __n = iVar4 - (int)__s;
      if ((int)sVar1 < iVar4 - (int)__s) {
        __n = sVar1;
      }
      if ((int)__n < 0x401) {
        memset(&local_458,0,0x400);
        memcpy(&local_458,__s,__n);
        sq_file_get_mac(auStack_58);
        uVar2 = MacToStr(auStack_50,auStack_58);
        nvram_set("mac_defwl",uVar2);
        nvram_set("mac_wl",auStack_50);
        uVar2 = MacToStr(auStack_50,auStack_58);
        nvram_set("mac_devorg",uVar2);
        uVar2 = MacToStr(auStack_50,auStack_58);
        nvram_set("mac_deflan",uVar2);
        nvram_set("mac_lan",auStack_50);
        iVar4 = 0;
        do {
          mac_add(auStack_58,1);
          uVar2 = jhl_nvget("mac_defwan",iVar4);
          uVar3 = MacToStr(auStack_50,auStack_58);
          nvram_set(uVar2,uVar3);
          iVar5 = iVar4 + 1;
          uVar2 = jhl_nvget("mac_wan",iVar4);
          nvram_set(uVar2,auStack_50);
          iVar4 = iVar5;
        } while (iVar5 < 4);
        jhl_parm_commit_real();
        local_458 = 0x2e71732f;
        local_454 = 0x6d7468;
        httpd_cgi_ret(param_1,&local_458,0,2);
        return;
      }
      pcVar6 = "file too long err!";
    }
  }
  iVar4 = sprintf((char *)&local_458,&DAT_00580454,pcVar6);
  httpd_cgi_ret(param_1,&local_458,iVar4,4);
  return;
}

