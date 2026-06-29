/* 
 * Function: arp_getWlanStaInfo 
 * Address: 0x47b2f4 
 * Callers:  
 * Callees:  
 */

int arp_getWlanStaInfo(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  byte *pbVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  undefined1 auStack_d90 [64];
  char acStack_d50 [16];
  uint *local_d40;
  undefined2 local_d3c;
  undefined2 local_d3a;
  uint local_d30;
  byte local_d2c [10];
  char local_d22 [3322];
  
  iVar1 = socket(2,1,0);
  strncpy(acStack_d50,"ra0",0x10);
  local_d40 = &local_d30;
  local_d3c = 0xd04;
  local_d3a = 0;
  uVar7 = 0x20;
  iVar6 = 0;
  if (iVar1 < 0) {
    fwrite("ioctl sock failed!\n",1,0x13,stderr);
  }
  else {
    iVar2 = ioctl(iVar1,0x8bef,acStack_d50);
    if (-1 < iVar2) {
      uVar5 = 0;
      close(iVar1);
      if (local_d30 != 0) {
        iVar1 = 0;
        pbVar4 = local_d2c + 1;
        do {
          uVar5 = uVar5 + 1;
          uVar3 = sys_find_ip(pbVar4);
          ether_etoa(pbVar4,auStack_d90);
          iVar2 = sprintf((char *)(param_1 + iVar6),
                          "%c{\"ssid\":\"%d\",\"i\":\"%u\",\"m\":\"%s\",\"x\":\"%d\"}",uVar7,
                          (uint)local_d2c[iVar1],
                          uVar3 >> 0x18 | (uVar3 & 0xff0000) >> 8 | (uVar3 & 0xff00) << 8 |
                          uVar3 << 0x18,auStack_d90,(int)local_d22[iVar1]);
          iVar6 = iVar6 + iVar2;
          iVar1 = iVar1 + 0x34;
          uVar7 = 0x2c;
          pbVar4 = pbVar4 + 0x34;
        } while (uVar5 < local_d30);
      }
      return iVar6;
    }
    fwrite("ioctl -> RTPRIV_IOCTL_GET_MAC_TABLE failed!\n",1,0x2c,stderr);
    close(iVar1);
  }
  return 0;
}

