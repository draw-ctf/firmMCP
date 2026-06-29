/* 
 * Function: mrcl_ips_get_type 
 * Address: 0x4279dc 
 * Callers: 0x4287ac(mrclen_asp) 
 * Callees:  
 */

undefined4 mrcl_ips_get_type(char *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  char *__s1;
  
  puVar1 = (undefined4 *)cl_ips_types;
  __s1 = (char *)cl_ips_types._4_4_;
  while( true ) {
    if (__s1 == (char *)0x0) {
      return 0;
    }
    iVar2 = strcmp(__s1,param_1);
    if (iVar2 == 0) break;
    __s1 = (char *)puVar1[3];
    puVar1 = puVar1 + 2;
  }
  return *puVar1;
}

