/* 
 * Function: filter_data 
 * Address: 0x4717b4 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret) 
 */

void filter_data(undefined4 param_1)

{
  char *pcVar1;
  FILE *__stream;
  uint uVar2;
  char *pcVar3;
  size_t sVar4;
  char *__s;
  int iVar5;
  uint uVar6;
  char acStack_23268 [4];
  char acStack_23264 [4];
  char acStack_23260 [6];
  char cStack_2325a;
  char acStack_a268 [255];
  char acStack_a169 [257];
  char acStack_a068 [64];
  undefined1 auStack_a028 [4];
  undefined4 local_a024;
  undefined4 local_a020;
  
  memset(acStack_a068,0,0x40);
  pcVar1 = (char *)httpd_get_parm(param_1,"id");
  if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\0')) {
    iVar5 = 0xe;
    acStack_23268[0] = '{';
    acStack_23268[1] = 'e';
    acStack_23268[2] = 'r';
    acStack_23268[3] = 'r';
    cStack_2325a = '\0';
    acStack_23264[0] = ':';
    acStack_23264[1] = '\'';
    acStack_23264[2] = 'n';
    acStack_23264[3] = 'o';
    acStack_23260[0] = 't';
    acStack_23260[1] = ' ';
    acStack_23260[2] = 'i';
    acStack_23260[3] = 'd';
    acStack_23260[4] = '\'';
    acStack_23260[5] = '}';
  }
  else {
    iVar5 = atoi(pcVar1);
    sprintf(acStack_a068,"%s/%s","/proc/wys_pg2/types",*(undefined4 *)(&DAT_005d4bb0 + iVar5 * 4));
    __stream = fopen(acStack_a068,"r");
    uVar2 = snprintf(acStack_23268,0x19000,"{shibie:\'");
    uVar6 = 0x18fff;
    if (uVar2 < 0x19000) {
      uVar6 = uVar2;
    }
    if (__stream != (FILE *)0x0) {
      __s = acStack_a169 + 1;
      pcVar3 = fgets(__s,0x100,__stream);
      while (pcVar3 != (char *)0x0) {
        iVar5 = memcmp(__s,"type",4);
        if (iVar5 == 0) {
          memset(acStack_a169 + 1,0,0x100);
        }
        else {
          sVar4 = strlen(__s);
          if (acStack_a169[sVar4] == '\n') {
            acStack_a169[sVar4] = '\0';
          }
          split_string(__s,0x3a,auStack_a028,0x2800);
          iVar5 = sprintf(acStack_23268 + uVar6,"%s:%s,",local_a020,local_a024);
          uVar6 = uVar6 + iVar5;
          memset(acStack_a169 + 1,0,0x100);
        }
        pcVar3 = fgets(__s,0x100,__stream);
      }
      fclose(__stream);
      snprintf(acStack_a268,0x100,"FILTER_%s",pcVar1);
      pcVar1 = (char *)nvram_get(acStack_a268);
      if (pcVar1 == (char *)0x0) {
        pcVar1 = " ";
      }
      pcVar3 = (char *)nvram_get("SHIBIE_enable_all");
      if (pcVar3 == (char *)0x0) {
        pcVar3 = "1";
      }
      uVar2 = snprintf(acStack_23268 + uVar6,0x19000,"\',all:\'%s\',shibie_enable:\'%s\'}",pcVar1,
                       pcVar3);
      if (0x18fff < uVar2) {
        uVar2 = 0x18fff;
      }
      httpd_cgi_ret(param_1,acStack_23268,uVar6 + uVar2,4);
      return;
    }
    iVar5 = uVar6 + 9;
    builtin_strncpy(acStack_23268 + uVar6,"\',al",4);
    builtin_strncpy(acStack_23264 + uVar6,"l:\'\'",4);
    acStack_23260[uVar6 + 1] = '\0';
    acStack_23260[uVar6] = '}';
  }
  httpd_cgi_ret(param_1,acStack_23268,iVar5,4);
  return;
}

