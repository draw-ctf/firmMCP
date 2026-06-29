/* 
 * Function: FUN_0047688c 
 * Address: 0x47688c 
 * Callers:  
 * Callees: 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc) 
 */

void FUN_0047688c(undefined4 param_1)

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
  char *pcVar9;
  int iVar10;
  int iVar11;
  char local_70 [2];
  char local_6e;
  undefined4 local_30;
  
  __s = (char *)mem_malloc(0x100000);
  if (__s != (char *)0x0) {
    uVar1 = jhl_nv_get_def("witwon_down_en");
    local_30 = jhl_nv_get_def("witown_down_select");
    uVar2 = jhl_nv_get_def("witwon_down_shibieID");
    uVar3 = jhl_nv_get_def("witwon_video_en");
    uVar4 = jhl_nv_get_def("witown_video_select");
    uVar5 = jhl_nv_get_def("witwon_video_shibieID");
    uVar6 = jhl_nv_get_def("witwon_web_en");
    uVar7 = jhl_nv_get_def("witown_web_select");
    uVar8 = jhl_nv_get_def("witwon_web_shibieID");
    pcVar9 = (char *)nvram_get("xwgl_all");
    if (pcVar9 == (char *)0x0) {
      pcVar9 = " ";
    }
    iVar10 = snprintf(__s,0x100000,
                      "{down_en:\'%s\',down_select:\'%s\',down_val:\'%s\',video_en:\'%s\',video_select:\'%s\',video_val:\'%s\',web_en:\'%s\',web_select:\'%s\',web_val:\'%s\',all:\'%s\'}"
                      ,uVar1,local_30,uVar2,uVar3,uVar4,uVar5,uVar6,uVar7,uVar8,pcVar9);
    iVar11 = 0xfffff;
    if (iVar10 < 0x100000) {
      iVar11 = iVar10;
    }
    httpd_cgi_ret(param_1,__s,iVar11,8);
    return;
  }
  local_6e = '\0';
  local_70[0] = '{';
  local_70[1] = '}';
  httpd_cgi_ret(param_1,local_70,2,4);
  return;
}

