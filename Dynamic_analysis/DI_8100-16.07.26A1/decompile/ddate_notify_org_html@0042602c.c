/* 
 * Function: ddate_notify_org_html 
 * Address: 0x42602c 
 * Callers:  
 * Callees:  
 */

void ddate_notify_org_html(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  
  uVar1 = get_name_hash("ddate_notify_org.htm");
  iVar2 = httpd_get_file("ddate_notify_org.htm",uVar1);
  if (iVar2 == 0) {
    uStack_d0 = 0x21fbc3;
    uStack_d8 = 0xd0d3bbc3;
    uStack_d4 = 0xfebcc4ce;
    httpd_cgi_ret(param_1,&uStack_d8,0xb,4);
    return;
  }
  uVar3 = *(undefined4 *)(**(int **)(iVar2 + 0x20) + 8);
  uVar1 = *(undefined4 *)(**(int **)(iVar2 + 0x20) + 4);
  *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 0x4000;
  *(char **)(param_1 + 0x1c) = "ddate_notify_org.htm";
  *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xfffffffd;
  httpd_send_html_file(param_1,"application/binary-file",uVar1,uVar3);
  return;
}

