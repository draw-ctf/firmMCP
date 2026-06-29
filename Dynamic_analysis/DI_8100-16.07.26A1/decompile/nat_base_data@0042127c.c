/* 
 * Function: nat_base_data 
 * Address: 0x42127c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4184d4(asp_lipp), 0x4322b4(get_wans_data) 
 */

void nat_base_data(undefined4 param_1)

{
  char *__s;
  char *pcVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  char local_68 [2];
  char local_66;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    asp_lipp(local_68,0x50);
    pcVar1 = (char *)nvram_get("portforward");
    if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
      pcVar1 = " ";
    }
    uVar2 = jhl_nv_get_def("nf_loopback");
    uVar3 = jhl_nv_get_def("nf_sports");
    uVar4 = jhl_nv_get_def("nf_dxtong");
    iVar5 = sprintf(__s,
                    "{\"mode\":\"%s\",\"nf_sports\":\"%s\",\"nf_dxtong\":\"%s\",\"portforward\":\"%s\",\"lipp\":\"%s\",\"wans\":"
                    ,uVar2,uVar3,uVar4,pcVar1,local_68);
    iVar6 = get_wans_data(__s + iVar5,0x100000 - iVar5);
    __s[iVar5 + iVar6] = '}';
    (__s + iVar5 + iVar6)[1] = '\0';
    httpd_cgi_ret(param_1,__s,iVar5 + iVar6 + 1,8);
    return;
  }
  local_66 = '\0';
  local_68[0] = '{';
  local_68[1] = '}';
  httpd_cgi_ret(param_1,local_68,2,4);
  return;
}

