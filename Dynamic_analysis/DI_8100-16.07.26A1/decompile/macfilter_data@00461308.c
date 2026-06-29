/* 
 * Function: macfilter_data 
 * Address: 0x461308 
 * Callers: 0x461538(macfilter_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

void macfilter_data(undefined4 param_1)

{
  char *__s;
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  char local_80 [20];
  char local_6c [4];
  undefined2 local_68;
  
  local_a0 = 0;
  local_9c = 0;
  local_98 = 0;
  local_94 = 0;
  local_90 = 0;
  local_8c = 0;
  local_88 = 0;
  local_84 = 0;
  __s = (char *)mem_malloc(0x100000);
  if (__s == (char *)0x0) {
    local_80[0x10] = 'o';
    local_80[0x11] = 'c';
    local_80[0x12] = ' ';
    local_80[0x13] = 'e';
    local_6c[0] = 'r';
    local_6c[1] = 'r';
    local_6c[2] = '\"';
    local_6c[3] = '}';
    local_68 = (ushort)local_68._1_1_ << 8;
    uVar2 = 0x18;
  }
  else {
    iVar1 = mem_malloc(0x80000);
    if (iVar1 != 0) {
      jhl_parm_get("macfilterAll",iVar1,0x80000);
      jhl_parm_get("macfilterAct",&local_a0,0x20);
      if ((char)local_a0 == '\0') {
        local_a0 = CONCAT22(local_a0._2_2_,0x30);
      }
      uVar2 = jhl_nv_get_def("macfilterWAN");
      iVar3 = sprintf(__s,"{\"def\":\"%s\",\"wan_en\":\"%s\",\"all\":\"%s\" }",&local_a0,uVar2,iVar1
                     );
      mem_free(iVar1);
      httpd_cgi_ret(param_1,__s,iVar3,8);
      return;
    }
    mem_free(__s);
    local_68._0_1_ = '}';
    local_68._1_1_ = '\0';
    local_80[0x10] = 'o';
    local_80[0x11] = 'c';
    local_80[0x12] = '2';
    local_80[0x13] = ' ';
    local_6c[0] = 'e';
    local_6c[1] = 'r';
    local_6c[2] = 'r';
    local_6c[3] = '\"';
    uVar2 = 0x19;
  }
  builtin_strncpy(local_80,"{\"err\":\"mem_mall",0x10);
  httpd_cgi_ret(param_1,local_80,uVar2,4);
  return;
}

