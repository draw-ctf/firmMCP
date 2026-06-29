/* 
 * Function: mrcl_wangtong_cgi 
 * Address: 0x428208 
 * Callers:  
 * Callees:  
 */

void mrcl_wangtong_cgi(int param_1)

{
  char *__s;
  undefined1 *puVar1;
  size_t sVar2;
  int iVar3;
  size_t sVar4;
  char *pcVar5;
  undefined4 uStack_a40;
  undefined4 uStack_a3c;
  undefined2 uStack_a38;
  char acStack_640 [256];
  char acStack_540 [256];
  undefined *puStack_440;
  char *pcStack_43c;
  undefined *puStack_438;
  char *pcStack_434;
  char *pcStack_430;
  undefined4 uStack_42c;
  char acStack_428 [1024];
  
  iVar3 = *(int *)(param_1 + 0x19220);
  pcVar5 = "Error reading file";
  __s = (char *)find_file_head(param_1,*(undefined4 *)(param_1 + 0x192a8),iVar3);
  if ((__s != (char *)0x0) &&
     (puVar1 = (undefined1 *)
               find_file_end(param_1,__s,iVar3 - ((int)__s - *(int *)(param_1 + 0x192a8))),
     puVar1 != (undefined1 *)0x0)) {
    sVar4 = (int)puVar1 - (int)__s;
    if ((int)sVar4 < 0x32001) {
      *puVar1 = 0;
      sVar2 = strlen(__s);
      if ((int)sVar2 < (int)sVar4) {
        sVar4 = sVar2;
      }
      sprintf(acStack_640,"/etc/mrcl/%s_tmp.txt","wangtong");
      f_write(acStack_640,__s,sVar4,0,0x1c0);
      iVar3 = judge_ipaddr_file_valid(acStack_640);
      if (iVar3 != 0) {
        unlink(acStack_640);
        sprintf(acStack_640,"/etc/mrcl/%s.txt","wangtong");
        sprintf(acStack_540,"mrcl_%s","wangtong");
        f_write(acStack_640,__s,sVar4,0,0x1c0);
        puStack_440 = &DAT_00487798;
        pcStack_43c = "mrcl_ips";
        uStack_42c = 0;
        puStack_438 = &DAT_00584384;
        pcStack_434 = "wangtong";
        pcStack_430 = acStack_640;
        _eval(&puStack_440,0,0,0);
        nvram_set_zipfile(acStack_540,acStack_640,0x32000);
        jhl_parm_commit();
        uStack_a40 = 0xbbbde1cc;
        uStack_a38 = 0x21;
        uStack_a3c = 0xa6b9c9b3;
        memset(acStack_428,0,0x400);
        iVar3 = snprintf(acStack_428,0x400,&DAT_00580eec,&uStack_a40);
        httpd_cgi_ret(param_1,acStack_428,iVar3,4);
        return;
      }
      unlink(acStack_640);
      sprintf((char *)&uStack_a40,&DAT_00580454,&DAT_00580fc8);
      goto LAB_00427e88;
    }
    pcVar5 = &DAT_00580fa8;
  }
  sprintf((char *)&uStack_a40,&DAT_00580454,pcVar5);
LAB_00427e88:
  memset(acStack_428,0,0x400);
  iVar3 = snprintf(acStack_428,0x400,&DAT_00580eec,&uStack_a40);
  httpd_cgi_ret(param_1,acStack_428,iVar3,4);
  return;
}

