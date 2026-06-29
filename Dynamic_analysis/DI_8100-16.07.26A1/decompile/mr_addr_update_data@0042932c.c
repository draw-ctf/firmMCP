/* 
 * Function: mr_addr_update_data 
 * Address: 0x42932c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void mr_addr_update_data(undefined4 param_1)

{
  char *__s;
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  char local_130 [4];
  char local_12c [4];
  char local_128 [4];
  char local_124 [4];
  char local_120 [4];
  char local_11c [4];
  char local_118;
  undefined4 local_30;
  
  __s = (char *)mem_malloc(0x400);
  if (__s != (char *)0x0) {
    local_30 = jhl_nv_get_def("mr_addr_update_en");
    uVar1 = jhl_nv_get_def("dianxin_update_path");
    uVar2 = jhl_nv_get_def("dianxin_modify_time");
    uVar3 = jhl_nv_get_def("wangtong_update_path");
    uVar4 = jhl_nv_get_def("wangtong_modify_time");
    uVar5 = jhl_nv_get_def("yidong_update_path");
    uVar6 = jhl_nv_get_def("yidong_modify_time");
    uVar7 = jhl_nv_get_def("jiaoyu_update_path");
    uVar8 = jhl_nv_get_def("jiaoyu_modify_time");
    uVar9 = jhl_nv_get_def("mr_addr_update_time");
    iVar10 = sprintf(__s,
                     "{\"mr_addr_update\":\"%s\",\"enable\":\"%s\",\"dianxin_path\":\"%s\",\"dianxin_mod_time\":\"%s\",\"wangtong_path\":\"%s\",\"wangtong_mod_time\":\"%s\",\"yidong_path\":\"%s\",\"yidong_mod_time\":\"%s\",\"jiaoyu_path\":\"%s\",\"jiaoyu_mod_time\":\"%s\",\"update_time\":\"%s\"}"
                     ,&DAT_00584bf0,local_30,uVar1,uVar2,uVar3,uVar4,uVar5,uVar6,uVar7,uVar8,uVar9);
    httpd_cgi_ret(param_1,__s,iVar10,8);
    return;
  }
  local_130[0] = '{';
  local_130[1] = '\"';
  local_130[2] = 'e';
  local_130[3] = 'r';
  local_12c[0] = 'r';
  local_12c[1] = '\"';
  local_12c[2] = ':';
  local_12c[3] = '\"';
  local_124[0] = 'm';
  local_124[1] = 'a';
  local_124[2] = 'l';
  local_124[3] = 'l';
  local_118 = '\0';
  local_128[0] = 'm';
  local_128[1] = 'e';
  local_128[2] = 'm';
  local_128[3] = '_';
  local_120[0] = 'o';
  local_120[1] = 'c';
  local_120[2] = ' ';
  local_120[3] = 'e';
  local_11c[0] = 'r';
  local_11c[1] = 'r';
  local_11c[2] = '\"';
  local_11c[3] = '}';
  httpd_cgi_ret(param_1,local_130,0x18,4);
  return;
}

