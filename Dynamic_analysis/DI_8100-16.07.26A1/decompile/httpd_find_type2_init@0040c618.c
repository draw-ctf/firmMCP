/* 
 * Function: httpd_find_type2_init 
 * Address: 0x40c618 
 * Callers: 0x413b14(main) 
 * Callees: 0x416ea0(get_name_hash) 
 */

void httpd_find_type2_init(void)

{
  int iVar1;
  undefined *puVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  
  puVar6 = &file_type2_str_hash;
  iVar5 = 0xfff;
  do {
    iVar5 = iVar5 + -1;
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  } while (-1 < iVar5);
  iVar5 = 0;
  if (file_type2_str != (undefined *)0x0) {
    iVar4 = 0;
    do {
      iVar5 = iVar5 + 1;
      iVar1 = get_name_hash(*(undefined4 *)((int)&file_type2_str + iVar4));
      piVar3 = &file_type2_str_hash + iVar1;
      iVar1 = *piVar3;
      *(int *)((int)&DAT_005cfb8c + iVar4) = iVar1;
      if (iVar1 != 0) {
        *(int *)(iVar1 + 4) = (int)&DAT_005cfb8c + iVar4;
      }
      puVar2 = (&file_type2_str)[iVar5 * 4];
      *(int **)((int)&DAT_005cfb90 + iVar4) = piVar3;
      *piVar3 = (int)&DAT_005cfb8c + iVar4;
      iVar4 = iVar5 * 0x10;
    } while (puVar2 != (undefined *)0x0);
  }
  return;
}

