/* 
 * Function: msp_info_htm 
 * Address: 0x44d74c 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x4117d8(httpd_send_mime_file), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x44d678(char_replace) 
 */

undefined4 msp_info_htm(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  char *pcVar5;
  int iVar6;
  undefined4 local_630;
  undefined4 local_62c;
  undefined4 local_628;
  undefined4 local_624;
  undefined4 local_620;
  undefined4 local_61c;
  undefined4 local_618;
  undefined2 local_614;
  undefined1 local_612;
  stat sStack_5b0;
  char local_518 [4];
  char local_514 [4];
  char local_510 [4];
  char local_50c [4];
  char local_508 [4];
  char local_504 [4];
  char local_500 [4];
  char local_4fc [2];
  char local_4fa;
  char local_118 [4];
  char local_114 [4];
  char local_110 [4];
  char local_10c [4];
  char local_108 [4];
  char local_104 [4];
  char local_100 [4];
  char local_fc [228];
  
  pcVar1 = (char *)httpd_get_parm(param_1,"flag");
  iVar2 = httpd_get_parm(param_1,"iface");
  if (pcVar1 == (char *)0x0) {
LAB_0044da3c:
    local_630 = 0xf3ceedb4;
    local_62c = 0xd3bbc33a;
    local_628 = 0x616c66d0;
    local_624 = CONCAT22(local_624._2_2_,0x67);
    uVar4 = httpd_cgi_ret(param_1,&local_630,0xd,4);
    return uVar4;
  }
  iVar3 = strcmp(pcVar1,"mem");
  if (iVar3 == 0) {
    pcVar1 = "cat /proc/meminfo > /tmp/msp.info";
  }
  else {
    iVar3 = strcmp(pcVar1,"slab");
    if (iVar3 == 0) {
      pcVar1 = "cat /proc/slabinfo > /tmp/msp.info";
    }
    else {
      iVar3 = strcmp(pcVar1,"ps");
      if (iVar3 == 0) {
        pcVar1 = "ps > /tmp/msp.info";
      }
      else {
        iVar3 = strcmp(pcVar1,"cmd");
        if (iVar3 != 0) {
          iVar3 = strcmp(pcVar1,"qos");
          if (iVar3 != 0) goto LAB_0044da3c;
          if (iVar2 == 0) {
            local_118[0] = 'w';
            local_118[1] = 'y';
            local_118[2] = 's';
            local_118[3] = ' ';
            local_fc[0] = 'n';
            local_fc[1] = 'f';
            local_fc[2] = 'o';
            local_fc[3] = '\0';
            local_114[0] = 'q';
            local_114[1] = 'o';
            local_114[2] = 's';
            local_114[3] = ' ';
            local_110[0] = 'd';
            local_110[1] = 'e';
            local_110[2] = 'v';
            local_110[3] = 'i';
            local_10c[0] = 'n';
            local_10c[1] = 'f';
            local_10c[2] = 'o';
            local_10c[3] = ' ';
            local_108[0] = '>';
            local_108[1] = ' ';
            local_108[2] = '/';
            local_108[3] = 't';
            local_104[0] = 'm';
            local_104[1] = 'p';
            local_104[2] = '/';
            local_104[3] = 'm';
            local_100[0] = 's';
            local_100[1] = 'p';
            local_100[2] = '.';
            local_100[3] = 'i';
          }
          else {
            sprintf(local_118,"wys qos skb %s > /tmp/msp.info",iVar2);
          }
          system(local_118);
          iVar2 = stat("/tmp/msp.info",&sStack_5b0);
          goto joined_r0x0044d954;
        }
        pcVar5 = (char *)httpd_get_parm(param_1,&DAT_0058569c);
        if ((pcVar5 == (char *)0x0) || (*pcVar5 == '\0')) {
          pcVar1 = local_518;
          local_518[0] = 'e';
          local_518[1] = 'c';
          local_518[2] = 'h';
          local_518[3] = 'o';
          local_4fa = '\0';
          local_514[0] = ' ';
          local_514[1] = '\"';
          local_514[2] = 'n';
          local_514[3] = 'o';
          local_510[0] = 't';
          local_510[1] = ' ';
          local_510[2] = 'c';
          local_510[3] = 'm';
          local_50c[0] = 'd';
          local_50c[1] = '\"';
          local_50c[2] = ' ';
          local_50c[3] = '>';
          local_508[0] = ' ';
          local_508[1] = '/';
          local_508[2] = 't';
          local_508[3] = 'm';
          local_504[0] = 'p';
          local_504[1] = '/';
          local_504[2] = 'm';
          local_504[3] = 's';
          local_500[0] = 'p';
          local_500[1] = '.';
          local_500[2] = 'i';
          local_500[3] = 'n';
          local_4fc[0] = 'f';
          local_4fc[1] = 'o';
        }
        else {
          pcVar1 = local_518;
          sprintf(pcVar1,"wys %s > /tmp/msp.info 2>&1",pcVar5);
        }
      }
    }
  }
  system(pcVar1);
  iVar2 = stat("/tmp/msp.info",&sStack_5b0);
joined_r0x0044d954:
  if (iVar2 == -1) {
    local_630 = 0xb3cdb5cf;
    local_62c = 0xedb4f6b3;
    local_624 = 0xfac9d0d3;
    local_612 = 0;
    local_628 = 0xbbc3203a;
    local_620 = 0x736dc9b3;
    local_61c = 0x6e692e70;
    local_618 = 0xc4ce6f66;
    local_614 = 0xfebc;
    uVar4 = httpd_cgi_ret(param_1,&local_630,0x1e,4);
  }
  else {
    iVar6 = sStack_5b0.st_atim.tv_sec + 0xa000;
    iVar2 = mem_malloc(sStack_5b0.st_atim.tv_sec + 10);
    iVar3 = mem_malloc(iVar6);
    if (iVar2 != 0) {
      if (iVar3 != 0) {
        f_read("/tmp/msp.info",iVar2,sStack_5b0.st_atim.tv_sec);
        uVar4 = char_replace(iVar2,iVar3,iVar6);
        httpd_send_mime_file(param_1,"application/binary-file",iVar3,uVar4);
        mem_free(iVar2);
        remove("/tmp/msp.info");
        return 0;
      }
      mem_free(iVar2);
    }
    local_630 = 0xb3cdb5cf;
    local_62c = 0xedb4f6b3;
    local_624 = 0xd6b7a8b7;
    local_61c = 0x21e6b4;
    local_628 = 0xdece203a;
    local_620 = 0xdac4e4c5;
    uVar4 = httpd_cgi_ret(param_1,&local_630,0x17,4);
  }
  return uVar4;
}

