/* 
 * Function: httpd_send_continue 
 * Address: 0x40e2e4 
 * Callers: 0x40e5a4(httpd_enable_write), 0x40ef18(httpd_start) 
 * Callees: 0x40ce38(httpd_send_data), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x413624(httpd_conn_close), 0x413e2c(httpd_conn_send_finish), 0x424a28(do_file) 
 */

undefined4 httpd_send_continue(int param_1)

{
  char *__s;
  size_t sVar1;
  int *piVar2;
  int iVar3;
  char *__format;
  int iVar4;
  char acStack_120 [256];
  
  do {
    iVar4 = *(int *)(param_1 + 0x19230);
    if (iVar4 == 0) {
LAB_0040e49c:
      if (*(int *)(param_1 + 0x1922c) < 1) {
        httpd_conn_send_finish(param_1);
        return 0xffffffff;
      }
      return 0;
    }
    iVar3 = *(int *)(param_1 + 0x19238);
    if (*(int *)(iVar4 + 0x18) <= iVar3) goto LAB_0040e49c;
    piVar2 = *(int **)(iVar3 * 4 + *(int *)(iVar4 + 0x20));
    *(int *)(param_1 + 0x19238) = iVar3 + 1;
    iVar3 = *piVar2;
    if (iVar3 == 1) {
      *(undefined1 *)(param_1 + 0x1a) = 0;
      iVar4 = piVar2[1];
      *(int *)(param_1 + 0x1922c) = piVar2[2];
      *(int *)(param_1 + 0x19224) = iVar4;
      iVar4 = httpd_send_data(param_1);
joined_r0x0040e3ac:
      if (iVar4 != 0) {
        return 0xffffffff;
      }
      iVar4 = *(int *)(param_1 + 0x1922c);
    }
    else {
      if (iVar3 != 2) {
        if (iVar3 != 3) goto LAB_0040e49c;
        iVar3 = *(int *)(iVar4 + 0x14);
        sprintf(acStack_120,"%s/%s",&DAT_004872c8,*(undefined4 *)(iVar4 + 8));
        __s = (char *)mem_malloc(iVar3 + 4);
        if (__s == (char *)0x0) {
          sVar1 = sprintf(acStack_120,"malloc(%d);err!",iVar3 + 4);
          send(*(int *)(param_1 + 0x19240),acStack_120,sVar1,0);
LAB_0040e528:
          httpd_conn_close(param_1);
          return 0xffffffff;
        }
        iVar4 = do_file(acStack_120,__s,iVar3);
        if (iVar4 != iVar3) {
          if (iVar4 == 0) {
            __format = "%s not exist !";
          }
          else {
            __format = "%s is modify !";
          }
          sVar1 = sprintf(__s,__format,acStack_120);
          send(*(int *)(param_1 + 0x19240),__s,sVar1,0);
          mem_free(__s);
          goto LAB_0040e528;
        }
        *(char **)(param_1 + 0x19224) = __s;
        *(undefined1 *)(param_1 + 0x1a) = 1;
        *(int *)(param_1 + 0x1922c) = iVar4;
        *(char **)(param_1 + 0x19228) = __s;
        iVar4 = httpd_send_data(param_1);
        goto joined_r0x0040e3ac;
      }
      (*(code *)piVar2[1])(param_1,piVar2[3]);
      iVar4 = *(int *)(param_1 + 0x1922c);
    }
    if (0 < iVar4) {
      return 0;
    }
  } while( true );
}

