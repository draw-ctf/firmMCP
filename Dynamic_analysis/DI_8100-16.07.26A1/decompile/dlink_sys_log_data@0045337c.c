/* 
 * Function: dlink_sys_log_data 
 * Address: 0x45337c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void dlink_sys_log_data(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  char local_80 [4];
  char local_7c [4];
  char local_78 [4];
  char local_74 [4];
  char local_70 [4];
  char local_6c [2];
  char local_6a;
  
  pcVar1 = (char *)mem_malloc(0x316a0);
  if (pcVar1 == (char *)0x0) {
    local_80[0] = '{';
    local_80[1] = 'e';
    local_80[2] = 'r';
    local_80[3] = 'r';
    local_7c[0] = ':';
    local_7c[1] = '\'';
    local_7c[2] = 'm';
    local_7c[3] = 'e';
    local_74[0] = 'l';
    local_74[1] = 'l';
    local_74[2] = 'o';
    local_74[3] = 'c';
    local_6a = '\0';
    local_78[0] = 'm';
    local_78[1] = '_';
    local_78[2] = 'm';
    local_78[3] = 'a';
    local_70[0] = ' ';
    local_70[1] = 'e';
    local_70[2] = 'r';
    local_70[3] = 'r';
    local_6c[0] = '\'';
    local_6c[1] = '}';
    pcVar1 = local_80;
    iVar5 = 0x16;
    uVar3 = 4;
  }
  else {
    iVar5 = 1;
    pcVar1[1] = '\0';
    *pcVar1 = '[';
    iVar2 = 1;
    do {
      iVar4 = iVar2 + 1;
      iVar2 = read_log_data(iVar2,pcVar1 + iVar5,0x316a0 - iVar5,0);
      iVar5 = iVar5 + iVar2;
      iVar2 = iVar4;
    } while (iVar4 < 0x16);
    iVar5 = iVar5 - (uint)(1 < iVar5);
    (pcVar1 + iVar5)[1] = '\0';
    pcVar1[iVar5] = ']';
    iVar5 = iVar5 + 1;
    uVar3 = 8;
  }
  httpd_cgi_ret(param_1,pcVar1,iVar5,uVar3);
  return;
}

