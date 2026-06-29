/* 
 * Function: thd_member_get_file 
 * Address: 0x452674 
 * Callers: 0x452918(thd_member_txt) 
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

int thd_member_get_file(undefined4 *param_1,size_t param_2)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  char *pcVar7;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  char *local_34;
  
  pcVar2 = (char *)mem_malloc(0x100000);
  iVar3 = 0;
  if (pcVar2 != (char *)0x0) {
    memset(param_1,0,param_2);
    *param_1 = 0x6e3a6e23;
    param_1[1] = 0x2c656d61;
    param_1[2] = 0x64693a69;
    param_1[3] = 0x743a642c;
    param_1[4] = 0x672c6468;
    param_1[5] = 0x6469673a;
    *(undefined1 *)((int)param_1 + 0x1a) = 0;
    *(undefined1 *)(param_1 + 6) = 0xd;
    *(undefined1 *)((int)param_1 + 0x19) = 10;
    pcVar4 = (char *)nvram_get("thd_group");
    if (pcVar4 == (char *)0x0) {
      pcVar4 = "";
    }
    iVar3 = sprintf((char *)((int)param_1 + 0x1a),"gids:%s\r\n",pcVar4);
    iVar3 = iVar3 + 0x1a;
    jhl_parm_get("thd_member2",pcVar2,0x100000);
    pcVar4 = (char *)((int)param_1 + iVar3);
    if (pcVar2 != (char *)0x0) {
      if (*pcVar2 != '\0') {
        pcVar7 = pcVar2;
        do {
          pcVar5 = strchr(pcVar7,0x3c);
          if (pcVar5 != (char *)0x0) {
            *pcVar5 = '\0';
            pcVar5 = pcVar5 + 1;
          }
          iVar6 = split_string(pcVar7,0x7c,&local_40,4);
          if (2 < iVar6) {
            if (local_34 != (char *)0x0) {
              cVar1 = *local_34;
              pcVar7 = local_34;
              while (cVar1 != '\0') {
                if (cVar1 == ',') {
                  *pcVar7 = '[';
                }
                else if (cVar1 == ';') {
                  *pcVar7 = ']';
                }
                if (pcVar7 == (char *)0xffffffff) break;
                pcVar7 = pcVar7 + 1;
                cVar1 = *pcVar7;
              }
            }
            iVar6 = sprintf(pcVar4,"{n:%s,i:%s,d:%s,g:%s}\r\n",local_40,local_3c,local_34,local_38);
            iVar3 = iVar3 + iVar6;
            pcVar4 = (char *)((int)param_1 + iVar3);
            if ((int)(param_2 - 0x32) < iVar3) break;
          }
          if ((pcVar5 == (char *)0x0) || (pcVar7 = pcVar5, *pcVar5 == '\0')) break;
        } while( true );
      }
      if (pcVar2 != (char *)0x0) {
        mem_free(pcVar2);
      }
    }
  }
  return iVar3;
}

