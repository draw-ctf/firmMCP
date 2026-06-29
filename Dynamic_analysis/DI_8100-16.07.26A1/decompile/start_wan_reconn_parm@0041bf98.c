/* 
 * Function: start_wan_reconn_parm 
 * Address: 0x41bf98 
 * Callers: 0x41e374(base_network1_asp), 0x42abdc(FUN_0042abdc) 
 * Callees:  
 */

uint start_wan_reconn_parm(void)

{
  __pid_t __pid;
  int iVar1;
  undefined4 uVar2;
  char *pcVar3;
  int iVar4;
  char *__src;
  uint uVar5;
  int iVar6;
  int iVar7;
  char acStack_d0 [32];
  char acStack_b0 [64];
  char acStack_70 [64];
  uint local_30 [2];
  
  uVar5 = 0;
  if (DAT_005d8680 != 0) {
    __pid = fork();
    if (__pid == -1) {
      perror("fork");
      uVar5 = 0;
    }
    else {
      if (__pid == 0) {
        iVar1 = sq_file_get_max_wan();
        DAT_005d8684 = 0;
        iVar7 = 0;
        do {
          iVar6 = iVar7 + 1;
          signal(iVar7,(__sighandler_t)0x0);
          iVar7 = iVar6;
        } while (iVar6 < 0x7f);
        iVar7 = 3;
        do {
          iVar6 = iVar7 + 1;
          close(iVar7);
          iVar7 = iVar6;
        } while (iVar6 < 0x8000);
        iVar7 = 0;
        nvram_init(0);
        signal(0x10,FUN_0041be78);
        if (0 < iVar1) {
          do {
            if (DAT_005d8684 != 0) break;
            uVar2 = jhl_nvget("wan_redial_stop",iVar7);
            nvram_unset(uVar2);
            uVar2 = jhl_nvget("wan_reconn_flag",iVar7);
            pcVar3 = (char *)nvram_get(uVar2);
            if ((pcVar3 != (char *)0x0) && (iVar6 = strcmp(pcVar3,PTR_s_1_005cfab4), iVar6 == 0)) {
              uVar2 = jhl_nvget("wan_old_proto",iVar7);
              pcVar3 = (char *)nvram_get(uVar2);
              if (pcVar3 != (char *)0x0) {
                uVar2 = jhl_nvget("wan_proto",iVar7);
                __src = (char *)nvram_get(uVar2);
                strncpy(acStack_70,__src,0x3f);
                strncpy(acStack_b0,pcVar3,0x3f);
                uVar2 = jhl_nvget("wan_proto",iVar7);
                nvram_set(uVar2,acStack_b0);
                jhl_stop_wan(iVar7);
                uVar2 = jhl_nvget("wan_proto",iVar7);
                nvram_set(uVar2,acStack_70);
                uVar2 = jhl_nvget("wan_old_proto",iVar7);
                nvram_unset(uVar2);
                uVar2 = jhl_nvget("wan_new_proto",iVar7);
                nvram_unset(uVar2);
              }
              if (DAT_005d8684 != 0) break;
              if (pcVar3 == (char *)0x0) {
                jhl_stop_wan(iVar7);
              }
              jhl_wan_start(2,iVar7);
              uVar2 = jhl_nvget("wan_reconn_flag",iVar7);
              nvram_unset(uVar2);
            }
            iVar7 = iVar7 + 1;
          } while (iVar7 < iVar1);
        }
        nvram_unset("jhttpd_child_pid");
                    /* WARNING: Subroutine does not return */
        exit(0);
      }
      iVar7 = 0;
      iVar6 = 0;
      iVar1 = sq_file_get_max_wan();
      sprintf(acStack_d0,"%d",__pid);
      nvram_set("jhttpd_child_pid",acStack_d0);
      if (0 < iVar1) {
        do {
          uVar2 = jhl_nvget("wan_reconn_flag",iVar6);
          iVar6 = iVar6 + 1;
          pcVar3 = (char *)nvram_get(uVar2);
          if (pcVar3 != (char *)0x0) {
            iVar4 = strcmp(pcVar3,"1");
            if (iVar4 == 0) {
              iVar7 = iVar7 + 1;
            }
          }
        } while (iVar6 < iVar1);
        if (5 < iVar7) {
          return 0;
        }
      }
      waitpid(__pid,(int *)local_30,0);
      uVar5 = local_30[0];
      if ((local_30[0] & 0x7f) == 0) {
        uVar5 = (int)(local_30[0] & 0xff00) >> 8;
      }
    }
  }
  return uVar5;
}

