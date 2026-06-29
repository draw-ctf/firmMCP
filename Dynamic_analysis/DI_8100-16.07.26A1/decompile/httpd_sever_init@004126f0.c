/* 
 * Function: httpd_sever_init 
 * Address: 0x4126f0 
 * Callers: 0x413b14(main) 
 * Callees: 0x411f50(setnonblocking) 
 */

undefined4 httpd_sever_init(undefined4 param_1,ushort param_2,int param_3)

{
  int iVar1;
  int iVar2;
  sockaddr local_38;
  undefined4 local_28 [2];
  
  local_28[0] = 1;
  DAT_005d1104 = socket(2,2,0);
  if (DAT_005d1104 == -1) {
    perror("socket");
  }
  else {
    setnonblocking(DAT_005d1104);
    local_28[0] = 1;
    local_38.sa_data._0_2_ = param_2 >> 8 | param_2 << 8;
    local_38.sa_family = 2;
    local_38.sa_data[6] = '\0';
    local_38.sa_data[7] = '\0';
    local_38.sa_data[8] = '\0';
    local_38.sa_data[9] = '\0';
    local_38.sa_data[10] = '\0';
    local_38.sa_data[0xb] = '\0';
    local_38.sa_data[0xc] = '\0';
    local_38.sa_data[0xd] = '\0';
    local_38.sa_data._2_4_ = param_1;
    setsockopt(DAT_005d1104,0xffff,4,local_28,4);
    iVar1 = bind(DAT_005d1104,&local_38,0x10);
    if (iVar1 == -1) {
      iVar1 = 0;
      do {
        iVar2 = bind(DAT_005d1104,&local_38,0x10);
        iVar1 = iVar1 + 1;
        if (iVar2 != -1) goto LAB_004127dc;
      } while (iVar1 < 10);
      perror("bind");
    }
    else {
LAB_004127dc:
      iVar1 = listen(DAT_005d1104,param_3);
      if (iVar1 != -1) {
        return 0;
      }
      perror("listen");
    }
  }
  return 0xffffffff;
}

