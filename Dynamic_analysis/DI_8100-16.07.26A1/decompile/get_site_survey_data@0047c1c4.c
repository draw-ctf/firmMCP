/* 
 * Function: get_site_survey_data 
 * Address: 0x47c1c4 
 * Callers:  
 * Callees: 0x47bf30(get_auth_mode), 0x47c02c(get_wireless_mod), 0x47c0b0(NetworkTypeInUseSanity) 
 */

int get_site_survey_data(int param_1,int param_2)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined1 *puVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  char acStack_23f0 [16];
  uint *local_23e0;
  undefined2 local_23dc;
  undefined2 local_23da;
  uint local_23d0;
  undefined1 auStack_23cc [8964];
  undefined1 auStack_c8 [32];
  undefined1 auStack_a8 [128];
  
  iVar2 = socket(2,1,0);
  strncpy(acStack_23f0,"ra0",0x10);
  local_23e0 = &local_23d0;
  local_23dc = 0x2304;
  local_23da = 0;
  uVar9 = 1;
  uVar10 = 0;
  iVar8 = 0;
  if (iVar2 < 0) {
    fwrite("ioctl sock failed!\n",1,0x13,stderr);
  }
  else {
    iVar3 = ioctl(iVar2,0x8bed,acStack_23f0);
    if (-1 < iVar3) {
      uVar11 = 0;
      close(iVar2);
      if (local_23d0 != 0) {
        puVar7 = auStack_23cc;
        do {
          if (param_2 < iVar8 + 0x40) break;
          uVar6 = *(uint *)(puVar7 + 0x28);
          if (uVar6 - 3 < 7) {
            if (uVar6 == 5) {
              uVar9 = *(uint *)(puVar7 + 0x30);
              uVar10 = 5;
            }
            else {
              iVar2 = *(int *)(puVar7 + 0x2c);
              if (iVar2 == 0) {
                if (uVar6 - 3 < 2) {
                  uVar9 = 8;
                  uVar10 = uVar6;
                  if (*(int *)(puVar7 + 0x34) == 1) {
                    uVar9 = *(uint *)(puVar7 + 0x30);
                  }
                }
                else {
                  uVar10 = uVar6;
                  if ((uVar6 - 6 < 2) && (uVar9 = 8, *(int *)(puVar7 + 0x44) == 1)) {
                    uVar9 = *(uint *)(puVar7 + 0x40);
                  }
                }
              }
              else {
                if ((uVar6 == 4) || (uVar6 == 7)) {
                  uVar10 = 9;
                  if ((iVar2 != 4) && (uVar10 = uVar6, iVar2 == 7)) {
                    uVar10 = 9;
                  }
                }
                else {
                  if ((uVar6 != 3) && (uVar6 != 6)) goto LAB_0047c314;
                  uVar10 = 8;
                  if ((iVar2 != 3) && (uVar10 = uVar6, iVar2 == 6)) {
                    uVar10 = 8;
                  }
                }
                uVar9 = 8;
                if (((*(uint *)(puVar7 + 0x30) == *(uint *)(puVar7 + 0x40)) &&
                    (*(int *)(puVar7 + 0x34) == *(int *)(puVar7 + 0x44))) &&
                   (*(int *)(puVar7 + 0x34) == 1)) {
                  uVar9 = *(uint *)(puVar7 + 0x30);
                }
              }
            }
          }
          else {
            uVar9 = *(uint *)(puVar7 + 0x50);
            uVar10 = uVar6;
          }
LAB_0047c314:
          uVar11 = uVar11 + 1;
          uVar1 = NetworkTypeInUseSanity(puVar7);
          ether_etoa(puVar7,auStack_c8);
          str_to_utf8(puVar7 + 8,puVar7[7],auStack_a8,0x80);
          uVar4 = get_auth_mode(uVar10 & 0xff,uVar9 & 0xff);
          uVar5 = get_wireless_mod(uVar1);
          iVar2 = sprintf((char *)(param_1 + iVar8),
                          "{\"ssid\":\"%s\",\"bssid\":\"%s\",\"channel\":\"%d\",\"auth_mode\":\"%s\",\"rssi\":\"%d dbm\",\"wireless_mode\":\"%s\"},"
                          ,auStack_a8,auStack_c8,(uint)(byte)puVar7[6],uVar4,(int)(char)puVar7[0x54]
                          ,uVar5);
          iVar8 = iVar8 + iVar2;
          puVar7 = puVar7 + 0x8c;
        } while (uVar11 < local_23d0);
        iVar8 = iVar8 - (uint)(0 < iVar8);
      }
      return iVar8;
    }
    fwrite("ioctl -> RTPRIV_IOCTL_GSITESURVEY failed!\n",1,0x2a,stderr);
    close(iVar2);
  }
  return 0;
}

