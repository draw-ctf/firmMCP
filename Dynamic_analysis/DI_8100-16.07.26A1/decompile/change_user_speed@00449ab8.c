/* 
 * Function: change_user_speed 
 * Address: 0x449ab8 
 * Callers: 0x449ea0(FUN_00449ea0) 
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

int change_user_speed(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined *puVar4;
  char *pcVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  char acStack_2a8 [128];
  char acStack_228 [128];
  char acStack_1a8 [128];
  char acStack_128 [128];
  char acStack_a8 [128];
  
  iVar1 = mem_malloc(0x100000);
  iVar8 = 0;
  if (iVar1 != 0) {
    puVar2 = (undefined4 *)mem_malloc(0x100000);
    if (puVar2 != (undefined4 *)0x0) {
      *puVar2 = 0x10;
      puVar2[3] = 10;
      puVar2[1] = 0x100000;
      iVar3 = jianhl_order_opt_fun(puVar2,0x100000);
      if (iVar3 == 0) {
        iVar3 = puVar2[5];
        puVar6 = puVar2 + 6;
        iVar7 = 0;
        if (0 < iVar3) {
          do {
            while ((puVar6[0x46] == param_1 && (puVar6[0x47] == param_2))) {
              memset(acStack_2a8,0,0x80);
              memset(acStack_228,0,0x80);
              memset(acStack_1a8,0,0x80);
              memset(acStack_128,0,0x80);
              memset(acStack_a8,0,0x80);
              sprintf(acStack_2a8,"%u",puVar6[0x25]);
              sprintf(acStack_228,"%u",param_3);
              sprintf(acStack_1a8,"%u",param_4);
              sprintf(acStack_128,"%d",(uint)*(ushort *)(puVar6 + 0x49));
              sprintf(acStack_a8,"%d",(uint)*(ushort *)((int)puVar6 + 0x126));
              puVar4 = &DAT_00584f88;
              if (*(char *)((int)puVar6 + 0x8f) != '\x01') {
                puVar4 = &DAT_005835d4;
              }
              pcVar5 = "1";
              if (*(char *)((int)puVar6 + 0x122) != '\x01') {
                pcVar5 = "0";
              }
              user_mod(*(undefined2 *)(puVar6 + 0x48),*(undefined1 *)((int)puVar6 + 0x8e),puVar6,
                       puVar6 + 0x10,puVar6[0x20],puVar6[0x21],puVar6 + 0x22,puVar6[0x24],
                       puVar6 + 0x26,acStack_2a8,acStack_228,acStack_1a8,puVar4,pcVar5,acStack_128,
                       acStack_a8);
              iVar3 = puVar2[5];
              iVar7 = iVar7 + 1;
              iVar8 = iVar8 + 1;
              puVar6 = puVar6 + 0x5f;
              if (iVar3 <= iVar7) goto LAB_00449d74;
            }
            iVar7 = iVar7 + 1;
            puVar6 = puVar6 + 0x5f;
          } while (iVar7 < iVar3);
        }
LAB_00449d74:
        jhl_parm_commit();
      }
    }
    if (iVar1 != 0) {
      mem_free(iVar1);
    }
    if (puVar2 != (undefined4 *)0x0) {
      mem_free(puVar2);
    }
  }
  return iVar8;
}

