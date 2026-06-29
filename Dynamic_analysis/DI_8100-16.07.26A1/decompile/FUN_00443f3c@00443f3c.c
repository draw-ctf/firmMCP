/* 
 * Function: FUN_00443f3c 
 * Address: 0x443f3c 
 * Callers:  
 * Callees: 0x443c70(__ip_msg_free), 0x443d14(__jhl_msg_free), 0x443d38(__ip_msg_find), 0x443ea8(__ip_msg_del_all) 
 */

undefined4 FUN_00443f3c(int param_1,int *param_2)

{
  undefined *puVar1;
  int *piVar2;
  undefined4 *puVar3;
  int iVar4;
  int *piVar5;
  undefined **ppuVar6;
  undefined **ppuVar7;
  int *piVar8;
  
  if (param_1 == 0) {
    ppuVar6 = (undefined **)ip_msg_list;
    if ((undefined **)ip_msg_list != &ip_msg_list) {
      do {
        ppuVar7 = (undefined **)*ppuVar6;
        __ip_msg_del_all(ppuVar6);
        puVar3 = (undefined4 *)ppuVar6[1];
        puVar1 = *ppuVar6;
        *puVar3 = puVar1;
        *(undefined4 **)(puVar1 + 4) = puVar3;
        *ppuVar6 = (undefined *)0x100100;
        ppuVar6[1] = &DAT_00200200;
        __ip_msg_free(ppuVar6);
        ppuVar6 = ppuVar7;
      } while (ppuVar7 != &ip_msg_list);
    }
  }
  else {
    piVar2 = (int *)__ip_msg_find();
    if (piVar2 != (int *)0x0) {
      if (param_2 == (int *)0x0) {
        __ip_msg_del_all(piVar2);
        piVar8 = (int *)piVar2[1];
        iVar4 = *piVar2;
        *piVar8 = iVar4;
        *piVar2 = 0x100100;
        *(int **)(iVar4 + 4) = piVar8;
        piVar2[1] = (int)&DAT_00200200;
        __ip_msg_free(piVar2);
      }
      else {
        piVar8 = (int *)piVar2[4];
        while( true ) {
          if (piVar2 + 4 == piVar8) {
            return 0;
          }
          if (piVar8 == param_2) break;
          piVar8 = (int *)*piVar8;
        }
        iVar4 = *piVar8;
        piVar5 = (int *)piVar8[1];
        *piVar5 = iVar4;
        *(int **)(iVar4 + 4) = piVar5;
        *piVar8 = 0x100100;
        piVar8[1] = (int)&DAT_00200200;
        __jhl_msg_free(piVar8);
        if ((int *)piVar2[4] == piVar2 + 4) {
          piVar8 = (int *)piVar2[1];
          iVar4 = *piVar2;
          *piVar8 = iVar4;
          *(int **)(iVar4 + 4) = piVar8;
          *piVar2 = 0x100100;
          piVar2[1] = (int)&DAT_00200200;
          __ip_msg_free(piVar2);
        }
      }
    }
  }
  return 0;
}

