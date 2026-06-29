/* 
 * Function: get_site_survey_info 
 * Address: 0x47cee8 
 * Callers: 0x47d338(wl_wds_apscan_data) 
 * Callees: 0x47bf30(get_auth_mode), 0x47c02c(get_wireless_mod), 0x47c0b0(NetworkTypeInUseSanity) 
 */

int get_site_survey_info(int param_1,int param_2)

{
  undefined1 uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined1 *puVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  char acStack_23f0 [16];
  uint *local_23e0;
  undefined2 local_23dc;
  undefined2 local_23da;
  uint local_23d0;
  undefined1 auStack_23cc [8964];
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined1 auStack_a8 [128];
  
  local_c8 = 0;
  local_c4 = 0;
  local_c0 = 0;
  local_bc = 0;
  local_b8 = 0;
  local_b4 = 0;
  local_b0 = 0;
  local_ac = 0;
  iVar2 = socket(2,1,0);
  strncpy(acStack_23f0,"ra0",0x10);
  local_23e0 = &local_23d0;
  local_23dc = 0x2304;
  local_23da = 0;
  iVar10 = 0;
  uVar9 = 1;
  uVar11 = 0;
  if (iVar2 < 0) {
    fwrite("ioctl sock failed!\n",1,0x13,stderr);
  }
  else {
    iVar3 = ioctl(iVar2,0x8bed,acStack_23f0);
    if (-1 < iVar3) {
      uVar12 = 0;
      close(iVar2);
      if (local_23d0 != 0) {
        puVar8 = auStack_23cc;
        do {
          if (param_2 - iVar10 < 0x80) {
            return iVar10;
          }
          uVar7 = *(uint *)(puVar8 + 0x28);
          if (uVar7 - 3 < 7) {
            if (uVar7 == 5) {
              uVar9 = *(uint *)(puVar8 + 0x30);
              uVar11 = 5;
            }
            else {
              iVar2 = *(int *)(puVar8 + 0x2c);
              if (iVar2 == 0) {
                if (uVar7 - 3 < 2) {
                  uVar9 = 8;
                  uVar11 = uVar7;
                  if (*(int *)(puVar8 + 0x34) == 1) {
                    uVar9 = *(uint *)(puVar8 + 0x30);
                  }
                }
                else {
                  uVar11 = uVar7;
                  if ((uVar7 - 6 < 2) && (uVar9 = 8, *(int *)(puVar8 + 0x44) == 1)) {
                    uVar9 = *(uint *)(puVar8 + 0x40);
                  }
                }
              }
              else {
                if ((uVar7 == 4) || (uVar7 == 7)) {
                  uVar11 = 9;
                  if ((iVar2 != 4) && (uVar11 = uVar7, iVar2 == 7)) {
                    uVar11 = 9;
                  }
                }
                else {
                  if ((uVar7 != 3) && (uVar7 != 6)) goto LAB_0047d050;
                  uVar11 = 8;
                  if ((iVar2 != 3) && (uVar11 = uVar7, iVar2 == 6)) {
                    uVar11 = 8;
                  }
                }
                uVar9 = 8;
                if (((*(uint *)(puVar8 + 0x30) == *(uint *)(puVar8 + 0x40)) &&
                    (*(int *)(puVar8 + 0x34) == *(int *)(puVar8 + 0x44))) &&
                   (*(int *)(puVar8 + 0x34) == 1)) {
                  uVar9 = *(uint *)(puVar8 + 0x30);
                }
              }
            }
          }
          else {
            uVar9 = *(uint *)(puVar8 + 0x50);
            uVar11 = uVar7;
          }
LAB_0047d050:
          iVar2 = (int)(char)puVar8[0x54];
          if (iVar2 < -0x32) {
            if (iVar2 < -0x50) {
              if (iVar2 < -0x5a) {
                uVar7 = 0;
              }
              else {
                uVar7 = (iVar2 * 0x1a + 0x924) / 10 & 0xffff;
              }
            }
            else {
              uVar7 = (iVar2 * 0x1a + 0x820) / 10 + 0x18U & 0xffff;
            }
          }
          else {
            uVar7 = 100;
          }
          str_to_utf8(puVar8 + 8,puVar8[7],auStack_a8,0x80);
          uVar12 = uVar12 + 1;
          uVar4 = MacToStr(&local_c8,puVar8);
          uVar1 = NetworkTypeInUseSanity(puVar8);
          uVar5 = get_wireless_mod(uVar1);
          uVar6 = get_auth_mode(uVar11 & 0xff,uVar9 & 0xff);
          iVar2 = sprintf((char *)(param_1 + iVar10),"%s|%s|%d|%s|%s|%d<",auStack_a8,uVar4,
                          (uint)(byte)puVar8[6],uVar5,uVar6,uVar7);
          iVar10 = iVar10 + iVar2;
          puVar8 = puVar8 + 0x8c;
        } while (uVar12 < local_23d0);
      }
      return iVar10;
    }
    fwrite("ioctl -> RTPRIV_IOCTL_GSITESURVEY failed!\n",1,0x2a,stderr);
    close(iVar2);
  }
  return 0;
}

