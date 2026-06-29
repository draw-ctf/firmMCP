/* 
 * Function: getWlanWdsInfo 
 * Address: 0x47bc20 
 * Callers: 0x47ca14(FUN_0047ca14) 
 * Callees: 0x47bb9c(GetEncryptType) 
 */

int getWlanWdsInfo(char *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 *puVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined1 auStack_410 [64];
  char acStack_3d0 [16];
  uint *local_3c0;
  undefined2 local_3bc;
  undefined2 local_3ba;
  uint local_3b0;
  undefined1 local_3ac [8];
  byte local_3a4 [892];
  
  iVar1 = socket(2,1,0);
  strncpy(acStack_3d0,param_1,0x10);
  local_3c0 = &local_3b0;
  local_3bc = 900;
  local_3ba = 0;
  uVar7 = 0x20;
  iVar6 = 0;
  if (iVar1 < 0) {
    fwrite("ioctl sock failed!\n",1,0x13,stderr);
  }
  else {
    iVar2 = ioctl(iVar1,0x8bfc,acStack_3d0);
    if (-1 < iVar2) {
      uVar5 = 0;
      close(iVar1);
      if (local_3b0 != 0) {
        puVar4 = local_3ac + 1;
        iVar1 = 0;
        do {
          ether_etoa(puVar4,auStack_410);
          uVar5 = uVar5 + 1;
          uVar3 = GetEncryptType(local_3ac[iVar1]);
          iVar2 = sprintf((char *)(param_2 + iVar6),
                          "%c{\"mac\":\"%s\",\"rssi\":%d,\"rssi2\":%d,\"encrypt\":\"%s\",\"conn_s\":\"%d\"}"
                          ,uVar7,auStack_410,(int)(char)local_3a4[iVar1 + 1],
                          (int)(char)local_3a4[iVar1 + 2],uVar3,(uint)local_3a4[iVar1]);
          iVar6 = iVar6 + iVar2;
          puVar4 = puVar4 + 0xe;
          uVar7 = 0x2c;
          iVar1 = iVar1 + 0xe;
        } while (uVar5 < local_3b0);
      }
      return iVar6;
    }
    fwrite("ioctl -> RTPRIV_IOCTL_WDS_GET_CONN_STATUS failed!\n",1,0x32,stderr);
    close(iVar1);
  }
  return 0;
}

