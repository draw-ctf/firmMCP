/* 
 * Function: httpd_send_usb_file 
 * Address: 0x410780 
 * Callers: 0x410c48(httpd_send_file) 
 * Callees: 0x40c860(FUN_0040c860), 0x40e9d0(httpd_send_big_file), 0x40f5f4(httpd_cgi_ret), 0x413330(mem_malloc), 0x4135d0(mem_free) 
 */

undefined4 httpd_send_usb_file(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  char *__s;
  char *__s_00;
  size_t sVar3;
  int iVar4;
  DIR *__dirp;
  dirent *pdVar5;
  int iVar6;
  tm *__tp;
  char *pcVar7;
  char *__s1;
  char acStack_1e0 [128];
  stat sStack_160;
  stat sStack_c8;
  undefined4 local_30;
  
  uVar1 = jhl_nv_get_def("lan_ipaddr");
  local_30 = 0;
  iVar2 = check_usb_state();
  if (iVar2 == 0) {
    puts("1: check failed");
    return 0xffffffff;
  }
  __s = (char *)mem_malloc(0x200);
  if (__s == (char *)0x0) {
    local_30 = 0xffffffff;
    puts("2: malloc failed");
    return local_30;
  }
  __s_00 = (char *)mem_malloc(0x200);
  if (__s_00 == (char *)0x0) {
    local_30 = 0xffffffff;
    puts("3: malloc failed");
  }
  else {
    pcVar7 = *(char **)(param_1 + 0x1c);
    sVar3 = strlen(pcVar7);
    if (pcVar7[sVar3 - 1] == '/') {
      pcVar7[sVar3 - 1] = '\0';
      pcVar7 = *(char **)(param_1 + 0x1c);
    }
    iVar2 = strcmp(pcVar7,"/usb");
    snprintf(__s,0x200,"/tmp/mnt/sda1/%s",pcVar7 + 5);
    iVar4 = stat(__s,&sStack_160);
    if (iVar4 != 0) {
      FUN_0040c860(__s);
      iVar4 = stat(__s,&sStack_160);
      if (iVar4 != 0) {
        local_30 = 0xffffffff;
        puts("3: stat failed");
        goto LAB_004108bc;
      }
    }
    if ((sStack_160.st_uid & 0xf000) == 0x4000) {
      pcVar7 = (char *)mem_malloc(0xfa000);
      if (pcVar7 == (char *)0x0) {
        local_30 = 0xffffffff;
        puts("3: dir malloc failed");
      }
      else {
        iVar4 = *(int *)(param_1 + 0x1c) + 5;
        iVar4 = sprintf(pcVar7,
                        "<html><head><META http-eqiu=\'Content-Type\' content=\'text/html; charset=UTF-8\'><title>%s - %s/</title></head><body><H1>%s - %s/</H1><hr><pre>"
                        ,uVar1,iVar4,uVar1,iVar4);
        __dirp = opendir(__s);
        if (__dirp != (DIR *)0x0) {
          while( true ) {
            pdVar5 = readdir(__dirp);
            __s1 = pdVar5->d_name;
            if ((pdVar5 == (dirent *)0x0) || (0xf9c00 < iVar4)) break;
            iVar6 = strcmp(__s1,".");
            if ((iVar6 != 0) && ((iVar2 != 0 || (iVar6 = strcmp(__s1,".."), iVar6 != 0)))) {
              sprintf(__s_00,"%s/%s",__s,__s1);
              iVar6 = stat(__s_00,&sStack_c8);
              if (iVar6 == 0) {
                __tp = localtime(&sStack_c8.st_ctim.tv_sec);
                strftime(acStack_1e0,0x80,"%F %H:%M:%S",__tp);
                if ((sStack_c8.st_uid & 0xf000) == 0x4000) {
                  iVar6 = sprintf(pcVar7 + iVar4,
                                  "%s   &lt;Directory&gt;  <A HREF=\'%s/%s\'>%s</A><br>\r\n",
                                  acStack_1e0,*(undefined4 *)(param_1 + 0x1c),__s1,__s1);
                  iVar4 = iVar4 + iVar6;
                }
                else {
                  iVar6 = sprintf(pcVar7 + iVar4,"%s   %ld   <A HREF=\'%s/%s\'>%s</A><br>\r\n",
                                  acStack_1e0,sStack_c8.st_atim.tv_sec,
                                  *(undefined4 *)(param_1 + 0x1c),__s1,__s1);
                  iVar4 = iVar4 + iVar6;
                }
              }
            }
          }
          closedir(__dirp);
        }
        builtin_strncpy(pcVar7 + iVar4,"</pre><hr></body></html>",0x19);
        *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 0x8000;
        httpd_cgi_ret(param_1,pcVar7,iVar4 + 0x18,8);
      }
    }
    else {
      httpd_send_big_file(param_1,__s,sStack_160.st_atim.tv_sec);
    }
  }
LAB_004108bc:
  if (__s != (char *)0x0) {
    mem_free(__s);
  }
  if (__s_00 != (char *)0x0) {
    mem_free(__s_00);
  }
  return local_30;
}

