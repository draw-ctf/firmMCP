/* 
 * Function: httpd_do_wwwparm 
 * Address: 0x40d83c 
 * Callers: 0x410e48(httpd_dowith_get), 0x4110e4(httpd_do_recv) 
 * Callees: 0x40c7e4(strlower) 
 */

undefined4 httpd_do_wwwparm(int param_1,char *param_2)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  size_t sVar9;
  
  pcVar2 = strchr(param_2,10);
  if ((pcVar2 != (char *)0x0) && (pcVar2 = pcVar2 + 1, pcVar2 != (char *)0x0)) {
    cVar1 = *pcVar2;
    while (cVar1 != '\0') {
      pcVar3 = strchr(pcVar2,10);
      if (pcVar3 != (char *)0x0) {
        *pcVar3 = '\0';
        pcVar3 = pcVar3 + 1;
      }
      pcVar4 = strchr(pcVar2,0x3a);
      if (pcVar4 != (char *)0x0) {
        *pcVar4 = '\0';
        pcVar4 = pcVar4 + 1;
        cVar1 = *pcVar4;
        while ((cVar1 != '\0' && ((cVar1 == ' ' || (cVar1 == '\t'))))) {
          pcVar4 = pcVar4 + 1;
          cVar1 = *pcVar4;
        }
        pcVar5 = strchr(pcVar4,0xd);
        if (pcVar5 != (char *)0x0) {
          *pcVar5 = '\0';
          strlower(pcVar2);
          iVar6 = strcmp(pcVar2,"content-length");
          if (iVar6 == 0) {
            uVar8 = J_atoi(pcVar4);
            *(undefined4 *)(param_1 + 0x19268) = uVar8;
            *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) | 0x80;
          }
          else {
            iVar6 = strcmp(pcVar2,"content-type");
            if (iVar6 == 0) {
              pcVar2 = strstr(pcVar4,"x-www-form-urlencoded");
              if (pcVar2 == (char *)0x0) {
                pcVar2 = strstr(pcVar4,"boundary=");
                if (pcVar2 != (char *)0x0) {
                  *(char **)(param_1 + 0x19278) = pcVar2 + 9;
                  sVar9 = strlen(pcVar2 + 9);
                  *(size_t *)(param_1 + 0x1927c) = sVar9;
                  *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) | 0x100;
                }
                goto LAB_0040d9a0;
              }
              uVar7 = *(uint *)(param_1 + 0x10) | 0x80000;
            }
            else {
              iVar6 = strcmp(pcVar2,"connection");
              if (iVar6 == 0) {
                strlower(pcVar4);
                iVar6 = strcmp(pcVar4,"keep-alive");
                if (iVar6 != 0) goto LAB_0040d9a0;
                uVar7 = *(uint *)(param_1 + 0x10) | 2;
              }
              else {
                iVar6 = strcmp(pcVar2,"cookie");
                if (iVar6 == 0) {
                  *(char **)(param_1 + 0x19260) = pcVar4;
                  pcVar2 = strstr(pcVar4,"wys_userid=");
                  if (pcVar2 == (char *)0x0) goto LAB_0040d9a0;
                  *(char **)(param_1 + 0x19284) = pcVar2;
                  uVar7 = *(uint *)(param_1 + 0x10) | 0x800;
                }
                else {
                  iVar6 = strcmp(pcVar2,"if-modified-since");
                  if (iVar6 == 0) {
                    pcVar2 = strchr(pcVar4,0x3b);
                    if (pcVar2 != (char *)0x0) {
                      *pcVar2 = '\0';
                    }
                    *(char **)(param_1 + 0x19264) = pcVar4;
                    uVar7 = *(uint *)(param_1 + 0x10) | 4;
                  }
                  else {
                    iVar6 = strcmp(pcVar2,"x-jhlss");
                    if (iVar6 == 0) {
                      *(char **)(param_1 + 0x1926c) = pcVar4;
                      uVar7 = *(uint *)(param_1 + 0x10) | 0x10;
                    }
                    else {
                      iVar6 = strcmp(pcVar2,"host");
                      if (iVar6 == 0) {
                        *(char **)(param_1 + 0x19270) = pcVar4;
                        uVar7 = *(uint *)(param_1 + 0x10) | 0x20;
                      }
                      else {
                        iVar6 = strcmp(pcVar2,"x-jhljson");
                        if (iVar6 == 0) {
                          uVar7 = *(uint *)(param_1 + 0x10) | 0x40;
                        }
                        else {
                          iVar6 = strcmp(pcVar2,"authorization");
                          if (iVar6 == 0) {
                            *(char **)(param_1 + 0x19274) = pcVar4;
                            uVar7 = *(uint *)(param_1 + 0x10) | 0x200;
                          }
                          else {
                            iVar6 = strcmp(pcVar2,"referer");
                            if (iVar6 == 0) {
                              *(char **)(param_1 + 0x19280) = pcVar4;
                              uVar7 = *(uint *)(param_1 + 0x10) | 0x400;
                            }
                            else {
                              iVar6 = strcmp(pcVar2,"user-agent");
                              if (iVar6 == 0) {
                                *(char **)(param_1 + 0x19288) = pcVar4;
                                uVar7 = *(uint *)(param_1 + 0x10) | 0x10000;
                              }
                              else {
                                iVar6 = strcmp(pcVar2,"range");
                                if (iVar6 != 0) goto LAB_0040d9a0;
                                *(char **)(param_1 + 0x1928c) = pcVar4;
                                uVar7 = *(uint *)(param_1 + 0x10) | 0x20000;
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
            *(uint *)(param_1 + 0x10) = uVar7;
          }
        }
      }
LAB_0040d9a0:
      if (pcVar3 == (char *)0x0) {
        return 0;
      }
      pcVar2 = pcVar3;
      cVar1 = *pcVar3;
    }
  }
  return 0;
}

