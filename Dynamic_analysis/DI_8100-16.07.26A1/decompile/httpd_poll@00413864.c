/* 
 * Function: httpd_poll 
 * Address: 0x413864 
 * Callers: 0x413b14(main) 
 * Callees: 0x40e5a4(httpd_enable_write), 0x4110e4(httpd_do_recv), 0x41207c(__httpd_conn_find), 0x413438(httpd_conn_add), 0x413624(httpd_conn_close) 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 httpd_poll(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  code *pcVar6;
  sockaddr sStack_38;
  socklen_t local_28 [2];
  
  iVar5 = 1;
  iVar1 = poll((pollfd *)&array_conn,curfds,param_1);
  if (0 < iVar1) {
    if ((_DAT_005e9cf6 & 1) != 0) {
      do {
        local_28[0] = 0x10;
        iVar2 = accept(DAT_005d1104,&sStack_38,local_28);
        while( true ) {
          if (iVar2 < 0) {
            iVar1 = iVar1 + -1;
            if (iVar1 < 1) {
              return 0;
            }
            goto LAB_004138d8;
          }
          iVar3 = httpd_conn_add(iVar2,&sStack_38,0);
          if (iVar3 != 0) break;
          local_28[0] = 0x10;
          iVar2 = accept(DAT_005d1104,&sStack_38,local_28);
        }
        close(iVar2);
      } while( true );
    }
LAB_004138d8:
    if ((DAT_005d1100 != -1) && (iVar5 = 2, (_DAT_005e9cfe & 1) != 0)) {
      do {
        local_28[0] = 0x10;
        iVar2 = accept(DAT_005d1100,&sStack_38,local_28);
        while( true ) {
          if (iVar2 < 0) {
            iVar1 = iVar1 + -1;
            if (iVar1 < 1) {
              return 0;
            }
            goto LAB_0041398c;
          }
          iVar3 = httpd_conn_add(iVar2,&sStack_38,DAT_005d1100);
          if (iVar3 == 0) break;
          close(iVar2);
          local_28[0] = 0x10;
          iVar2 = accept(DAT_005d1100,&sStack_38,local_28);
        }
      } while( true );
    }
LAB_0041398c:
    if (iVar5 < (int)curfds) {
      piVar4 = &array_conn + iVar5 * 2;
      do {
        if ((-1 < *piVar4) && ((*(ushort *)((int)piVar4 + 6) & 0xd) != 0)) {
          iVar2 = __httpd_conn_find();
          if (iVar2 == 0) {
            close(*piVar4);
            *piVar4 = -1;
          }
          else {
            pcVar6 = httpd_do_recv;
            if (((*(ushort *)((int)piVar4 + 6) & 1) == 0) &&
               (pcVar6 = httpd_enable_write, (*(ushort *)((int)piVar4 + 6) >> 2 & 1) == 0)) {
              pcVar6 = httpd_conn_close;
            }
            (*pcVar6)(iVar2);
          }
          iVar1 = iVar1 + -1;
          if (iVar1 < 1) {
            return 0;
          }
        }
        iVar5 = iVar5 + 1;
        piVar4 = piVar4 + 2;
      } while (iVar5 < (int)curfds);
    }
  }
  return 0;
}

