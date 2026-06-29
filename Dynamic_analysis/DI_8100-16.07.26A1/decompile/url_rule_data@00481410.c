/* 
 * Function: url_rule_data 
 * Address: 0x481410 
 * Callers: 0x481784(url_rule_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void url_rule_data(undefined4 param_1)

{
  char *__s;
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  char local_90 [4];
  char local_8c [4];
  char local_88 [4];
  char local_84 [4];
  char local_80 [4];
  char local_7c [4];
  char local_78;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    uVar1 = jhl_nv_get_def("urlAct");
    uVar2 = jhl_nv_get_def("urlBlock");
    uVar3 = jhl_nv_get_def("url_group");
    uVar4 = jhl_nv_get_def("url_rules");
    uVar4 = get_json_data(uVar4);
    uVar5 = jhl_nv_get_def("urlto");
    uVar6 = jhl_nv_get_def("urltoz");
    iVar7 = snprintf(__s,0x100000,
                     "{\"def\":\"%s\",\"block\":\"%s\",\"gid\":\"%s\",\"all\":\"%s\",\"tiao\":\"%s\",\"tiaozhuan\":\"%s\" }"
                     ,uVar1,uVar2,uVar3,uVar4,uVar5,uVar6);
    iVar8 = 0xfffff;
    if (iVar7 < 0x100000) {
      iVar8 = iVar7;
    }
    httpd_cgi_ret(param_1,__s,iVar8,8);
    return;
  }
  local_88[0] = 'm';
  local_88[1] = 'e';
  local_88[2] = 'm';
  local_88[3] = '_';
  local_78 = '\0';
  local_8c[0] = 'r';
  local_8c[1] = '\"';
  local_8c[2] = ':';
  local_8c[3] = '\"';
  local_84[0] = 'm';
  local_84[1] = 'a';
  local_84[2] = 'l';
  local_84[3] = 'l';
  local_80[0] = 'o';
  local_80[1] = 'c';
  local_80[2] = ' ';
  local_80[3] = 'e';
  local_90[0] = '{';
  local_90[1] = '\"';
  local_90[2] = 'e';
  local_90[3] = 'r';
  local_7c[0] = 'r';
  local_7c[1] = 'r';
  local_7c[2] = '\"';
  local_7c[3] = '}';
  httpd_cgi_ret(param_1,local_90,0x18,4);
  return;
}

