/* 
 * Function: reinit_yun_hi_name_list 
 * Address: 0x433374 
 * Callers:  
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

void reinit_yun_hi_name_list(void)

{
  undefined **ppuVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined1 auStack_38 [32];
  
  iVar5 = 0;
  iVar2 = mem_malloc(0x5000);
  ppuVar1 = (undefined **)yun_hi_name_list;
  if (iVar2 == 0) {
    puts("malloc err");
  }
  else {
    for (; ppuVar1 != &yun_hi_name_list; ppuVar1 = (undefined **)*ppuVar1) {
      uVar3 = MacToStr(auStack_38,ppuVar1 + 10);
      iVar4 = sprintf((char *)(iVar2 + iVar5),"%s|%s<",ppuVar1 + 2,uVar3);
      iVar5 = iVar5 + iVar4;
    }
    nvram_set("yun_hi_name_list",iVar2);
    jhl_parm_commit_real();
    mem_free(iVar2);
  }
  return;
}

