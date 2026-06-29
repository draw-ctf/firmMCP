/* 
 * Function: exec_service_timeout 
 * Address: 0x4179dc 
 * Callers: 0x417ce8(exec_service_asp) 
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void exec_service_timeout(int param_1)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  char *pcVar8;
  char *pcVar9;
  undefined4 local_218 [5];
  undefined1 local_204 [4];
  char acStack_200 [488];
  
  pcVar2 = (char *)httpd_get_parm(param_1,"exec_service");
  *(int *)(param_1 + 0x192b0) = *(int *)(param_1 + 0x192b0) + 1;
  if (*(int *)(param_1 + 0x192b4) == 0) {
    pcVar3 = (char *)nvram_get("action_service");
    if (pcVar3 != (char *)0x0) {
      iVar4 = strcmp(pcVar3,pcVar2);
      if (iVar4 == 0) {
        pcVar2 = "{\"ret\":1,\"msg\":\"action_service yet run\"}";
        pcVar3 = (char *)local_218;
        do {
          pcVar9 = pcVar3;
          pcVar8 = pcVar2;
          uVar5 = *(undefined4 *)(pcVar8 + 4);
          uVar6 = *(undefined4 *)(pcVar8 + 8);
          uVar7 = *(undefined4 *)(pcVar8 + 0xc);
          *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
          *(undefined4 *)(pcVar9 + 4) = uVar5;
          *(undefined4 *)(pcVar9 + 8) = uVar6;
          *(undefined4 *)(pcVar9 + 0xc) = uVar7;
          pcVar3 = pcVar9 + 0x10;
          pcVar2 = pcVar8 + 0x10;
        } while (pcVar8 + 0x10 != "et run\"}");
        cVar1 = pcVar8[0x18];
        *(undefined4 *)(pcVar9 + 0x14) = *(undefined4 *)(pcVar8 + 0x14);
        pcVar9[0x18] = cVar1;
        pcVar3[0] = 'e';
        pcVar3[1] = 't';
        pcVar3[2] = ' ';
        pcVar3[3] = 'r';
        iVar4 = 0x28;
        goto LAB_00417ad0;
      }
    }
    pcVar3 = (char *)nvram_get("action_service");
    if (pcVar3 != (char *)0x0) {
      iVar4 = strcmp(pcVar3,"");
      if (iVar4 == 0) {
        iVar4 = httpd_get_parm(param_1,"action_iface");
        if (iVar4 != 0) {
          nvram_set("action_iface",iVar4);
        }
        nvram_set("action_service",pcVar2);
        kill(1,0x10);
        *(undefined4 *)(param_1 + 0x192b4) = 1;
        *(undefined4 *)(param_1 + 0x192b0) = 0;
        goto LAB_00417bcc;
      }
    }
    if (*(int *)(param_1 + 0x192b0) < 0xb) {
LAB_00417bcc:
      iVar4 = jiffies_get();
      *(int *)(param_1 + 0x192a0) = param_1;
      *(code **)(param_1 + 0x1929c) = exec_service_timeout;
      *(int *)(param_1 + 0x19298) = iVar4 + 1000;
      add_timer(param_1 + 0x19290);
      return;
    }
LAB_00417b38:
    if (*(int *)(param_1 + 0x192b4) == 0) {
      pcVar2 = "before";
    }
    else {
      pcVar2 = "after";
    }
    iVar4 = sprintf((char *)local_218,"{\"ret\":1,\"msg\":\"%s\"}",pcVar2);
  }
  else {
    pcVar3 = (char *)nvram_get("action_service");
    if (pcVar3 != (char *)0x0) {
      iVar4 = strcmp(pcVar3,pcVar2);
      if (iVar4 == 0) {
        if (*(int *)(param_1 + 0x192b0) < 0x15) goto LAB_00417bcc;
        goto LAB_00417b38;
      }
    }
    local_218[0] = 0x6572227b;
    local_218[1] = 0x303a2274;
    local_204[0] = 0;
    local_218[2] = 0x736d222c;
    local_218[3] = 0x223a2267;
    local_218[4] = 0x7d226b6f;
    iVar4 = 0x14;
  }
LAB_00417ad0:
  httpd_cgi_ret(param_1,local_218,iVar4,4);
  return;
}

