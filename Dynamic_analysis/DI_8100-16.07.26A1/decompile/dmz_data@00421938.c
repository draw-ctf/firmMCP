/* 
 * Function: dmz_data 
 * Address: 0x421938 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4184d4(asp_lipp), 0x41a100(get_nvarms) 
 */

void dmz_data(undefined4 param_1)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  char local_78 [2];
  char local_76;
  undefined *local_28;
  undefined *local_24;
  undefined *local_20;
  undefined *local_1c;
  undefined *local_18;
  
  local_28 = PTR_s_dmz_enable_005d4514;
  local_18 = PTR_s__005d4524;
  local_24 = PTR_s_dmz_ipaddr_005d4518;
  local_20 = PTR_s_dmz_sip_005d451c;
  local_1c = PTR_s__005d4520;
  puVar1 = (undefined1 *)mem_malloc(5000);
  if (puVar1 != (undefined1 *)0x0) {
    asp_lipp(local_78,0x50);
    puVar1[1] = 0;
    *puVar1 = 0x7b;
    iVar2 = get_nvarms(&local_28,puVar1 + 1,4999);
    iVar3 = sprintf(puVar1 + iVar2 + 1,"\"lipp\":\"%s\"}",local_78);
    httpd_cgi_ret(param_1,puVar1,iVar2 + 1 + iVar3,8);
    return;
  }
  local_76 = '\0';
  local_78[0] = '{';
  local_78[1] = '}';
  httpd_cgi_ret(param_1,local_78,2,4);
  return;
}

