/* 
 * Function: radius_data 
 * Address: 0x454598 
 * Callers: 0x454788(radius_asp) 
 * Callees: 0x40f5f4(httpd_cgi_ret) 
 */

void radius_data(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  int iVar11;
  char acStack_2830 [10240];
  undefined4 local_30;
  undefined4 local_2c;
  
  local_30 = jhl_nv_get_def("rd_en");
  local_2c = jhl_nv_get_def("rd_auth");
  uVar1 = jhl_nv_get_def("rd_acct");
  uVar2 = jhl_nv_get_def("http_hadmin");
  uVar3 = jhl_nv_get_def("http_hadminpwd");
  uVar4 = jhl_nv_get_def("rd_key");
  uVar5 = jhl_nv_get_def("rd_ip");
  uVar6 = jhl_nv_get_def("rd_id");
  uVar7 = jhl_nv_get_def("rd_coa");
  uVar8 = jhl_nv_get_def("rd_dev");
  uVar9 = jhl_nv_get_def("rd_get_user");
  uVar10 = jhl_nv_get_def("rd_auth_mode");
  iVar11 = sprintf(acStack_2830,
                   "{\"en\":\"%s\",\"auth\":\"%s\",\"acct\":\"%s\",\"user\":\"%s\",\"pwd\":\"%s\",\"key\":\"%s\",\"ip\":\"%s\",\"id\":\"%s\",\"coa\":\"%s\",\"dev\":\"%s\",\"get_user\":\"%s\",\"auth_mode\":\"%s\"}"
                   ,local_30,local_2c,uVar1,uVar2,uVar3,uVar4,uVar5,uVar6,uVar7,uVar8,uVar9,uVar10);
  httpd_cgi_ret(param_1,acStack_2830,iVar11,4);
  return;
}

