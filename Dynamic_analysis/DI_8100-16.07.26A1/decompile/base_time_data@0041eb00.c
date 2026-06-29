/* 
 * Function: base_time_data 
 * Address: 0x41eb00 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x418128(asp_time), 0x41a100(get_nvarms) 
 */

void base_time_data(undefined4 param_1)

{
  undefined4 *puVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  char local_18 [2];
  char local_16;
  
  puVar1 = (undefined4 *)mem_malloc(0x400);
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = 0x7472227b;
    puVar1[1] = 0x22656d69;
    *(undefined1 *)(puVar1 + 2) = 0x3a;
    *(undefined1 *)((int)puVar1 + 9) = 0x22;
    *(undefined1 *)((int)puVar1 + 10) = 0;
    iVar2 = asp_time((int)puVar1 + 10);
    pcVar3 = (char *)((int)puVar1 + iVar2 + 10);
    *pcVar3 = '\"';
    iVar2 = iVar2 + 0xc;
    pcVar3[1] = ',';
    pcVar3[2] = '\0';
    iVar4 = get_nvarms(base_time_nvarms,(int)puVar1 + iVar2,0x400 - iVar2);
    uVar5 = nvram_get("time_type");
    iVar6 = sprintf((char *)((int)puVar1 + iVar2 + iVar4),"\"time_type\":\"%s\"}",uVar5);
    httpd_cgi_ret(param_1,puVar1,iVar2 + iVar4 + iVar6,8);
    return;
  }
  local_16 = '\0';
  local_18[0] = '{';
  local_18[1] = '}';
  httpd_cgi_ret(param_1,local_18,2,4);
  return;
}

