/* 
 * Function: get_mrcl_type_data 
 * Address: 0x428940 
 * Callers: 0x428de8(mrcl_rule_data), 0x462f80(mrprot_data) 
 * Callees:  
 */

int get_mrcl_type_data(undefined1 *param_1)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  
  param_1[1] = 0;
  *param_1 = 0x5b;
  iVar4 = 1;
  pcVar1 = (char *)nvram_get("mrcl_1_en");
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"1");
    if (iVar2 == 0) {
      iVar4 = 0x14;
      *(undefined4 *)(param_1 + 1) = 0x2274227b;
      *(undefined4 *)(param_1 + 5) = 0x222c313a;
      *(undefined4 *)(param_1 + 9) = 0x223a226e;
      *(undefined4 *)(param_1 + 0xd) = 0xc5d0e7b5;
      *(undefined4 *)(param_1 + 0x11) = 0x2c7d22;
    }
  }
  pcVar1 = (char *)nvram_get("mrcl_2_en");
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"1");
    if (iVar2 == 0) {
      puVar3 = (undefined4 *)(param_1 + iVar4);
      iVar4 = iVar4 + 0x13;
      *puVar3 = 0x2274227b;
      puVar3[1] = 0x222c323a;
      puVar3[2] = 0x223a226e;
      puVar3[3] = 0xa8cdf8cd;
      puVar3[4] = 0x2c7d22;
    }
  }
  pcVar1 = (char *)nvram_get("mrcl_3_en");
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"1");
    if (iVar2 == 0) {
      puVar3 = (undefined4 *)(param_1 + iVar4);
      iVar4 = iVar4 + 0x13;
      *puVar3 = 0x2274227b;
      puVar3[1] = 0x222c333a;
      puVar3[2] = 0x223a226e;
      puVar3[3] = 0xafb6c6d2;
      puVar3[4] = 0x2c7d22;
    }
  }
  pcVar1 = (char *)nvram_get("mrcl_4_en");
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"1");
    if (iVar2 == 0) {
      puVar3 = (undefined4 *)(param_1 + iVar4);
      iVar4 = iVar4 + 0x15;
      *puVar3 = 0x2274227b;
      puVar3[1] = 0x222c343a;
      puVar3[2] = 0x223a226e;
      puVar3[3] = 0xfdd3ccbd;
      puVar3[4] = 0x7d22f8cd;
      *(undefined1 *)(puVar3 + 5) = 0x2c;
      *(undefined1 *)((int)puVar3 + 0x15) = 0;
    }
  }
  pcVar1 = (char *)nvram_get("mrcl_5_en");
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"1");
    if (iVar2 == 0) {
      puVar3 = (undefined4 *)(param_1 + iVar4);
      iVar4 = iVar4 + 0x13;
      *puVar3 = 0x2274227b;
      puVar3[1] = 0x222c353a;
      puVar3[2] = 0x223a226e;
      puVar3[3] = 0xfccbe4c6;
      puVar3[4] = 0x2c7d22;
    }
  }
  pcVar1 = (char *)nvram_get("mrcl_6_en");
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"1");
    if (iVar2 == 0) {
      puVar3 = (undefined4 *)(param_1 + iVar4);
      iVar4 = iVar4 + 0x16;
      *puVar3 = 0x2274227b;
      puVar3[1] = 0x222c363a;
      puVar3[2] = 0x223a226e;
      puVar3[3] = 0xa8b6d4d7;
      puVar3[4] = 0x2231e5d2;
      *(undefined1 *)(puVar3 + 5) = 0x7d;
      *(undefined1 *)((int)puVar3 + 0x15) = 0x2c;
      *(undefined1 *)((int)puVar3 + 0x16) = 0;
    }
  }
  pcVar1 = (char *)nvram_get("mrcl_7_en");
  if (pcVar1 != (char *)0x0) {
    iVar2 = strcmp(pcVar1,"1");
    if (iVar2 == 0) {
      puVar3 = (undefined4 *)(param_1 + iVar4);
      iVar4 = iVar4 + 0x16;
      *puVar3 = 0x2274227b;
      puVar3[1] = 0x222c373a;
      puVar3[2] = 0x223a226e;
      puVar3[3] = 0xa8b6d4d7;
      puVar3[4] = 0x2232e5d2;
      *(undefined1 *)(puVar3 + 5) = 0x7d;
      *(undefined1 *)((int)puVar3 + 0x15) = 0x2c;
      *(undefined1 *)((int)puVar3 + 0x16) = 0;
    }
  }
  puVar3 = (undefined4 *)(param_1 + iVar4);
  *puVar3 = 0x2274227b;
  puVar3[1] = 0x3535323a;
  puVar3[2] = 0x226e222c;
  puVar3[3] = 0xb4ce223a;
  puVar3[4] = 0xf0b1b6ca;
  puVar3[5] = 0x7d22c4b5;
  *(undefined1 *)(puVar3 + 6) = 0;
  (param_1 + iVar4 + 0x18)[1] = 0;
  param_1[iVar4 + 0x18] = 0x5d;
  return iVar4 + 0x19;
}

