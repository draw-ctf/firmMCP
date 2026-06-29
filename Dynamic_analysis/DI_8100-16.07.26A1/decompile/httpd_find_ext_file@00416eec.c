/* 
 * Function: httpd_find_ext_file 
 * Address: 0x416eec 
 * Callers: 0x410c48(httpd_send_file), 0x416f74(httpd_file_ext_add), 0x4176d4(httpd_set_xx) 
 * Callees:  
 */

undefined4 * httpd_find_ext_file(char *param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)(&gl_vfile_ext_hash)[param_2];
  while( true ) {
    if (puVar2 == (undefined4 *)0x0) {
      return (undefined4 *)0x0;
    }
    iVar1 = strcmp((char *)puVar2[3],param_1);
    if (iVar1 == 0) break;
    puVar2 = (undefined4 *)*puVar2;
  }
  return puVar2;
}

