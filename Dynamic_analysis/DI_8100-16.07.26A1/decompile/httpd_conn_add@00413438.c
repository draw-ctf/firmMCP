/* 
 * Function: httpd_conn_add 
 * Address: 0x413438 
 * Callers: 0x413864(httpd_poll) 
 * Callees: 0x411f50(setnonblocking), 0x41211c(__httpd_enter_hash), 0x4123e8(httpd_conn_epoll_add), 0x4133b4(__httpd_conn_m_alloc) 
 */

undefined4 httpd_conn_add(uint param_1,int *param_2,int param_3)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar1 = (int *)__httpd_conn_m_alloc();
  uVar2 = 0xffffffff;
  if (piVar1 != (int *)0x0) {
    piVar1[0x6491] = param_3;
    piVar1[0x6490] = param_1;
    iVar5 = param_2[3];
    iVar4 = param_2[2];
    iVar3 = *param_2;
    piVar1[0x6493] = param_2[1];
    piVar1[0x6495] = iVar5;
    piVar1[0x6494] = iVar4;
    piVar1[0x6492] = iVar3;
    piVar1[0x648a] = 0;
    *(undefined1 *)(piVar1 + 6) = 0;
    *(undefined1 *)((int)piVar1 + 0x19) = 0;
    piVar1[7] = 0;
    piVar1[8] = 0;
    piVar1[0x64aa] = 0;
    *(undefined1 *)((int)piVar1 + 0x1a) = 0;
    piVar1[0x648b] = 0;
    piVar1[0x6489] = 0;
    *(undefined1 *)((int)piVar1 + 0x1b) = 0;
    piVar1[0x6488] = 0;
    piVar1[0x64b1] = 0;
    piVar1[0x68b2] = 0;
    piVar1[0x68b3] = 0;
    piVar1[0x68b4] = 0;
    piVar1[0x68b5] = 0;
    piVar1[0x68d6] = 0;
    setnonblocking(param_1);
    httpd_conn_epoll_add(piVar1);
    __httpd_enter_hash(param_1 & 0xfff,piVar1);
    piVar1[0x64a8] = (int)piVar1;
    ll_httpd_conn_all_num = ll_httpd_conn_all_num + 1;
    ll_httpd_conn_dd_num = ll_httpd_conn_dd_num + 1;
    *piVar1 = (int)ll_httpd_conn_used;
    ll_httpd_conn_used[1] = (int)piVar1;
    ll_httpd_conn_used = piVar1;
    piVar1[1] = (int)&ll_httpd_conn_used;
    iVar3 = jiffies_get();
    piVar1[0x64a6] = iVar3 + 5000;
    piVar1[0x64a7] = (int)httpd_keep_alive_timeout;
    add_timer(piVar1 + 0x64a4);
    uVar2 = 0;
  }
  return uVar2;
}

