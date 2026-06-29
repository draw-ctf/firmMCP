/* 
 * Function: httpd_get_file 
 * Address: 0x40d7b4 
 * Callers: 0x410c48(httpd_send_file), 0x4176d4(httpd_set_xx), 0x425e9c(org_html) 
 * Callees:  
 */

undefined4 * httpd_get_file(char *param_1,int param_2)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)(&gl_file_hash)[param_2];
  while( true ) {
    if (puVar2 == (undefined4 *)0x0) {
      return (undefined4 *)0x0;
    }
    iVar1 = strcmp((char *)puVar2[2],param_1);
    if (iVar1 == 0) break;
    puVar2 = (undefined4 *)*puVar2;
  }
  return puVar2;
}

