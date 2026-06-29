/* 
 * Function: setnonblocking 
 * Address: 0x411f50 
 * Callers: 0x4126f0(httpd_sever_init), 0x4128d0(httpd_tggl_init), 0x413438(httpd_conn_add) 
 * Callees:  
 */

undefined4 setnonblocking(int param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar1 = fcntl(param_1,3,0);
  iVar2 = fcntl(param_1,4,uVar1 | 0x80);
  uVar3 = 0xffffffff;
  if (iVar2 != -1) {
    uVar3 = 0;
  }
  return uVar3;
}

