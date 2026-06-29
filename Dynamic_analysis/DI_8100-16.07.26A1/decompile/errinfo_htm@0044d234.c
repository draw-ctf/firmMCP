/* 
 * Function: errinfo_htm 
 * Address: 0x44d234 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

undefined4 errinfo_htm(undefined4 param_1)

{
  char *pcVar1;
  char *__s;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  short sVar5;
  int iVar6;
  char local_13a8 [8];
  int local_13a0;
  undefined4 local_139c;
  undefined4 local_1398;
  int local_1394;
  char acStack_1390 [4976];
  
  pcVar1 = (char *)httpd_get_parm(param_1,"num");
  iVar6 = 0;
  __s = (char *)mem_malloc(5000);
  if (__s == (char *)0x0) {
    local_13a8[0] = 'm';
    local_13a8[1] = 'a';
    local_13a8[2] = 'l';
    local_13a8[3] = 'l';
    local_13a8[4] = 'o';
    local_13a8[5] = 'c';
    local_13a8[6] = ' ';
    local_13a8[7] = 'e';
    local_13a0._0_1_ = 'r';
    local_13a0._1_1_ = 'r';
    local_13a0._2_1_ = '\n';
    local_13a0._3_1_ = '\0';
    __s = local_13a8;
    iVar2 = 0xb;
    uVar4 = 4;
    goto LAB_0044d418;
  }
  memset(local_13a8,0,5000);
  if (pcVar1 == (char *)0x0) {
LAB_0044d388:
    local_139c = 5;
    local_13a8[4] = '\x18';
    local_13a8[5] = '\x10';
    local_13a8[6] = '\0';
    local_13a8[7] = '\0';
    local_13a8[0] = '\x01';
    local_13a8[1] = '\0';
    local_13a8[2] = '\0';
    local_13a8[3] = '\0';
    local_1398 = iVar6;
    iVar6 = jianhl_order_opt_fun(local_13a8,0x1018);
    if (iVar6 != 0) {
LAB_0044d580:
      builtin_strncpy(__s,"get opt err",0xc);
      return 0xb;
    }
    if (local_13a0 == 0) {
      if (local_1394 != 1) {
        iVar2 = 9;
        builtin_strncpy(__s,"not info\n",10);
        goto LAB_0044d408;
      }
      iVar2 = sprintf(__s,acStack_1390);
    }
    else {
      if (local_13a0 - 1U < 0x38) {
        pcVar1 = *(char **)(jhlret_err_str + local_13a0 * 4);
        if (pcVar1 == (char *)0x0) {
          pcVar1 = "not find err!";
        }
      }
      else {
        pcVar1 = "not find err!";
      }
      iVar2 = sprintf(__s,"err:%s \n",pcVar1);
    }
    uVar4 = 8;
  }
  else {
    iVar2 = memcmp(pcVar1,"mem",3);
    sVar5 = 1;
    if (iVar2 != 0) {
      iVar2 = memcmp(pcVar1,"cache",4);
      if (iVar2 == 0) {
        sVar5 = 2;
        goto LAB_0044d2e0;
      }
LAB_0044d370:
      if (pcVar1 != (char *)0x0) {
        iVar6 = atoi(pcVar1);
      }
      goto LAB_0044d388;
    }
LAB_0044d2e0:
    local_13a8[0] = '\x01';
    local_13a8[1] = '\0';
    local_13a8[2] = '\0';
    local_13a8[3] = '\0';
    local_139c = 8;
    local_13a8[4] = -0x78;
    local_13a8[5] = '\x13';
    local_13a8[6] = '\0';
    local_13a8[7] = '\0';
    local_1394 = 0x1370;
    local_1398 = CONCAT22(local_1398._2_2_,sVar5);
    iVar2 = jianhl_order_opt_fun(local_13a8,5000);
    if (iVar2 != 0) goto LAB_0044d580;
    if (local_13a0 == 0) {
      if (local_1398._2_2_ < 2) {
        iVar2 = 9;
        builtin_strncpy(__s,"not info\n",10);
      }
      else {
        iVar2 = sprintf(__s,acStack_1390);
      }
    }
    else {
      if (local_13a0 - 1U < 0x38) {
        pcVar3 = *(char **)(jhlret_err_str + local_13a0 * 4);
        if (pcVar3 == (char *)0x0) {
          pcVar3 = "not find err!";
        }
      }
      else {
        pcVar3 = "not find err!";
      }
      iVar2 = sprintf(__s,"err:%s \n",pcVar3);
    }
    if (sVar5 == 0) goto LAB_0044d370;
LAB_0044d408:
    uVar4 = 8;
  }
LAB_0044d418:
  uVar4 = httpd_cgi_ret(param_1,__s,iVar2,uVar4);
  return uVar4;
}

