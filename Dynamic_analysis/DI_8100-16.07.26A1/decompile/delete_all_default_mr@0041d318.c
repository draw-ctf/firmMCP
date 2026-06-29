/* 
 * Function: delete_all_default_mr 
 * Address: 0x41d318 
 * Callers:  
 * Callees: 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

undefined4 delete_all_default_mr(void)

{
  char *__s1;
  char *__src;
  int iVar1;
  size_t sVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  char *__dest;
  char *__dest_00;
  int iVar6;
  undefined4 local_aa8 [512];
  undefined1 *local_2a8 [128];
  undefined1 auStack_a8 [128];
  
  __dest = (char *)0x0;
  __s1 = (char *)mem_malloc(0x100000);
  __dest_00 = (char *)0x0;
  iVar6 = 0;
  uVar4 = 0;
  if (__s1 == (char *)0x0) {
    return 0xffffffff;
  }
  __src = (char *)mem_malloc(0x100000);
  if (__src != (char *)0x0) {
    __dest = (char *)mem_malloc(0x100000);
    if (__dest != (char *)0x0) {
      __dest_00 = (char *)mem_malloc(0x100000);
      if (__dest_00 != (char *)0x0) {
        jhl_parm_get("mrprot",__s1,0x100000);
        iVar1 = strcmp(__s1," ");
        if (iVar1 != 0) {
          sVar2 = strlen(__s1);
          if (9 < sVar2) {
            strncpy(__dest_00,__s1,0xfffff);
            iVar1 = split_string(__dest_00,0x3c,local_aa8,0x200);
            if (0 < iVar1) {
              puVar5 = local_aa8;
              do {
                iVar3 = split_string(*puVar5,0x7c,local_2a8,0x80);
                iVar1 = iVar1 + -1;
                puVar5 = puVar5 + 1;
                if (10 < iVar3) {
                  strncpy(__dest,__s1,0xfffff);
                  iVar3 = get_output_name_nvparm_del_str
                                    (__dest,0x3c,0xd,"default_",8,0x7c,0,__src,auStack_a8,0x80);
                  if (iVar3 != 0) {
                    iVar6 = iVar6 + 1;
                    strncpy(__s1,__src,0xfffff);
                    local_2a8[0] = auStack_a8;
                    set_rule_to_kernel(&DAT_0057fdac,&DAT_0057fda8,local_2a8);
                  }
                }
              } while (iVar1 != 0);
              if (iVar6 != 0) {
                jhl_parm_set("mrprot",__s1);
                uVar4 = 1;
                goto LAB_0041d420;
              }
            }
            uVar4 = 1;
            goto LAB_0041d420;
          }
        }
        *__s1 = '\0';
        goto LAB_0041d420;
      }
    }
  }
  uVar4 = 0xffffffff;
LAB_0041d420:
  if (__s1 != (char *)0x0) {
    mem_free(__s1);
  }
  if (__src != (char *)0x0) {
    mem_free(__src);
  }
  if (__dest != (char *)0x0) {
    mem_free(__dest);
  }
  if (__dest_00 != (char *)0x0) {
    mem_free(__dest_00);
  }
  return uVar4;
}

