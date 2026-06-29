/* 
 * Function: usb_upload_do_rcv 
 * Address: 0x457258 
 * Callers:  
 * Callees: 0x40cca0(httpd_get_parm), 0x40f5f4(httpd_cgi_ret), 0x41202c(httpd_release_caches), 0x413330(mem_malloc), 0x4135d0(mem_free), 0x413624(httpd_conn_close), 0x457198(search_str) 
 */

undefined4 usb_upload_do_rcv(int param_1)

{
  char cVar1;
  bool bVar2;
  bool bVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  uint uVar7;
  size_t sVar8;
  ssize_t sVar9;
  FILE *pFVar10;
  void *__dest;
  uint uVar11;
  size_t sVar12;
  char *pcVar13;
  undefined4 local_6c8;
  undefined4 local_6c4;
  uint local_6c0;
  uint local_6bc;
  undefined1 local_6b8;
  char acStack_648 [512];
  char acStack_448 [512];
  char acStack_248 [512];
  char *local_48;
  undefined *local_44;
  char *local_40;
  char *local_3c;
  undefined4 local_38;
  int local_30;
  
  memset(&local_6c8,0,0x80);
  memset(acStack_448,0,0x200);
  memset(acStack_248,0,0x200);
  local_30 = -1;
  uVar4 = httpd_get_parm(param_1,"filename");
  cVar1 = *(char *)(param_1 + 0x19);
  bVar2 = false;
  if (cVar1 == '\0') {
    if (*(int *)(param_1 + 0x1a2d0) != 0) {
      mem_free();
      *(undefined4 *)(param_1 + 0x1a2d0) = 0;
    }
    *(undefined4 *)(param_1 + 0x1a2d4) = 0;
    iVar5 = mem_malloc(0x19000);
    *(int *)(param_1 + 0x1a2d0) = iVar5;
    if (iVar5 != 0) {
      snprintf(acStack_448,0x200,"/tmp/mnt/sda1/upload/%s",uVar4);
      snprintf(acStack_248,0x200,"/tmp/mnt/sda1/tmp/%s",uVar4);
      create_dir2(acStack_448);
      create_dir2(acStack_248);
      if (*(FILE **)(param_1 + 0x1a2cc) != (FILE *)0x0) {
        fclose(*(FILE **)(param_1 + 0x1a2cc));
        *(undefined4 *)(param_1 + 0x1a2cc) = 0;
      }
      pFVar10 = fopen(acStack_248,"wb");
      *(FILE **)(param_1 + 0x1a2cc) = pFVar10;
      if (pFVar10 == (FILE *)0x0) {
        local_6c8 = 0xaabff2b4;
        local_6b8 = 0;
        local_6c4 = 0xb1cad9c1;
        local_6c0 = 0xfebcc4ce;
        local_6bc = 0xdcb0a7ca;
        goto LAB_00457474;
      }
      sVar12 = *(int *)(param_1 + 0x19220) - *(int *)(param_1 + 0x1925c);
      *(size_t *)(param_1 + 0x1a2d4) = sVar12;
      if (0 < (int)sVar12) {
        memcpy(*(void **)(param_1 + 0x1a2d0),(void *)(*(int *)(param_1 + 0x1925c) + param_1 + 0x220)
               ,sVar12);
      }
      *(code **)(param_1 + 0x192a4) = usb_upload_do_rcv;
      memset((void *)(param_1 + 0x1a2d8),0,0x80);
      *(undefined4 *)(param_1 + 0x1a358) = 0;
      iVar5 = search_str(*(undefined4 *)(param_1 + 0x1a2d0),*(undefined4 *)(param_1 + 0x1a2d4),
                         "\r\n",2);
      if (iVar5 != 0) {
        sVar12 = iVar5 - (int)*(void **)(param_1 + 0x1a2d0);
        if (0x7c < sVar12) {
          sVar12 = 0x7c;
        }
        *(undefined1 *)(param_1 + 0x1a2d8) = 0xd;
        *(undefined1 *)(param_1 + 0x1a2d9) = 10;
        memcpy((void *)(param_1 + 0x1a2da),*(void **)(param_1 + 0x1a2d0),sVar12);
        *(size_t *)(param_1 + 0x1a358) = sVar12 + 2;
      }
      iVar5 = search_str(*(undefined4 *)(param_1 + 0x1a2d0),*(undefined4 *)(param_1 + 0x1a2d4),
                         "filename=",9);
      if ((iVar5 == 0) ||
         (iVar5 = search_str(iVar5 + 9,
                             *(int *)(param_1 + 0x1a2d4) -
                             ((iVar5 + 9) - *(int *)(param_1 + 0x1a2d0)),"\r\n\r\n",4), iVar5 == 0))
      {
        *(undefined1 *)(param_1 + 0x19) = 7;
        goto LAB_00457810;
      }
LAB_0045786c:
      __dest = *(void **)(param_1 + 0x1a2d0);
      iVar5 = (iVar5 + 4) - (int)__dest;
      sVar12 = *(int *)(param_1 + 0x1a2d4) - iVar5;
      *(size_t *)(param_1 + 0x1a2d4) = sVar12;
      memmove(__dest,(void *)((int)__dest + iVar5),sVar12);
      *(undefined1 *)(*(int *)(param_1 + 0x1a2d0) + *(int *)(param_1 + 0x1a2d4)) = 0;
      *(undefined1 *)(param_1 + 0x19) = 8;
LAB_004578ac:
      iVar5 = search_str(*(undefined4 *)(param_1 + 0x1a2d0),*(undefined4 *)(param_1 + 0x1a2d4),
                         param_1 + 0x1a2d8,*(undefined4 *)(param_1 + 0x1a358));
      bVar3 = false;
      if (iVar5 == 0) {
        if (*(int *)(param_1 + 0x1a2d4) <= *(int *)(param_1 + 0x1a358)) goto LAB_00457810;
        sVar12 = *(int *)(param_1 + 0x1a2d4) - *(int *)(param_1 + 0x1a358);
      }
      else {
        bVar3 = true;
        sVar12 = iVar5 - *(int *)(param_1 + 0x1a2d0);
      }
      if (0 < (int)sVar12) {
        sVar8 = fwrite(*(void **)(param_1 + 0x1a2d0),1,sVar12,*(FILE **)(param_1 + 0x1a2cc));
        if (sVar8 != sVar12) {
          puVar6 = &DAT_00586960;
          local_6c8 = 0xebc8b4d0;
          goto LAB_00457364;
        }
        fflush(*(FILE **)(param_1 + 0x1a2cc));
        sVar8 = *(int *)(param_1 + 0x1a2d4) - sVar12;
        *(size_t *)(param_1 + 0x1a2d4) = sVar8;
        memmove(*(void **)(param_1 + 0x1a2d0),(void *)((int)*(void **)(param_1 + 0x1a2d0) + sVar12),
                sVar8);
        *(undefined1 *)(*(int *)(param_1 + 0x1a2d0) + *(int *)(param_1 + 0x1a2d4)) = 0;
      }
      if (!bVar3) {
LAB_00457810:
        iVar5 = jiffies_get();
        mod_timer(param_1 + 0x19290,iVar5 + 30000);
        return 0;
      }
      if (*(FILE **)(param_1 + 0x1a2cc) != (FILE *)0x0) {
        fclose(*(FILE **)(param_1 + 0x1a2cc));
        *(undefined4 *)(param_1 + 0x1a2cc) = 0;
      }
      if (*(int *)(param_1 + 0x1a2d0) != 0) {
        mem_free();
        *(undefined4 *)(param_1 + 0x1a2d0) = 0;
      }
      *(undefined4 *)(param_1 + 0x1a2d4) = 0;
      snprintf(acStack_448,0x200,"/tmp/mnt/sda1/upload/%s",uVar4);
      snprintf(acStack_248,0x200,"/tmp/mnt/sda1/tmp/%s",uVar4);
      local_48 = "mv";
      local_44 = &DAT_00580be4;
      local_38 = 0;
      local_40 = acStack_248;
      local_3c = acStack_448;
      _eval(&local_48,0,0,0);
      local_30 = 0;
      local_6c8 = 0xabb4cfc9;
      local_6c4 = 0xa6b9c9b3;
      local_6c0 = local_6c0 & 0xffffff00;
      httpd_release_caches();
      goto LAB_004574dc;
    }
    puVar6 = &DAT_005868d4;
    local_6c8 = 0xe4c5d6b7;
LAB_00457364:
    local_6c4 = puVar6[1];
    local_6c0 = puVar6[2];
    local_6bc = local_6bc & 0xffffff00;
    pFVar10 = *(FILE **)(param_1 + 0x1a2cc);
    if (pFVar10 != (FILE *)0x0) goto LAB_00457390;
LAB_00457488:
    if (*(int *)(param_1 + 0x1a2d0) != 0) goto LAB_004573ac;
LAB_00457494:
    *(undefined4 *)(param_1 + 0x1a2d4) = 0;
    snprintf(acStack_248,0x200,"/tmp/mnt/sda1/tmp/%s",uVar4);
    unlink(acStack_248);
    httpd_release_caches();
  }
  else {
    if (cVar1 == '\a') {
      sVar9 = recv(*(int *)(param_1 + 0x19240),
                   (void *)(*(int *)(param_1 + 0x1a2d0) + *(int *)(param_1 + 0x1a2d4)),
                   0x19000 - *(int *)(param_1 + 0x1a2d4),0);
      if (sVar9 < 0) goto LAB_00457af4;
      if (sVar9 != 0) {
        iVar5 = *(int *)(param_1 + 0x1a2d4) + sVar9;
        *(int *)(param_1 + 0x1a2d4) = iVar5;
        if ((*(int *)(param_1 + 0x1a358) == 0) &&
           (iVar5 = search_str(*(undefined4 *)(param_1 + 0x1a2d0),iVar5,"\r\n",2), iVar5 != 0)) {
          sVar12 = iVar5 - (int)*(void **)(param_1 + 0x1a2d0);
          *(undefined1 *)(param_1 + 0x1a2d9) = 10;
          *(undefined1 *)(param_1 + 0x1a2d8) = 0xd;
          memcpy((void *)(param_1 + 0x1a2da),*(void **)(param_1 + 0x1a2d0),sVar12);
          *(size_t *)(param_1 + 0x1a358) = sVar12 + 2;
        }
        iVar5 = search_str(*(undefined4 *)(param_1 + 0x1a2d0),*(undefined4 *)(param_1 + 0x1a2d4),
                           "filename=",9);
        if ((iVar5 == 0) ||
           (iVar5 = search_str(iVar5 + 9,
                               *(int *)(param_1 + 0x1a2d4) -
                               ((iVar5 + 9) - *(int *)(param_1 + 0x1a2d0)),"\r\n\r\n",4), iVar5 == 0
           )) {
          if (*(int *)(param_1 + 0x1a2d4) == 0x19000) {
            memmove(*(void **)(param_1 + 0x1a2d0),
                    (void *)((int)*(void **)(param_1 + 0x1a2d0) + 0xc800),0xc800);
            *(undefined4 *)(param_1 + 0x1a2d4) = 0xc800;
            *(undefined1 *)(*(int *)(param_1 + 0x1a2d0) + 0xc800) = 0;
          }
          goto LAB_00457810;
        }
        goto LAB_0045786c;
      }
LAB_00457ad0:
      bVar2 = true;
    }
    else {
      if (cVar1 == '\b') {
        sVar9 = recv(*(int *)(param_1 + 0x19240),
                     (void *)(*(int *)(param_1 + 0x1a2d0) + *(int *)(param_1 + 0x1a2d4)),
                     0x19000 - *(int *)(param_1 + 0x1a2d4),0);
        if (-1 < sVar9) {
          if (sVar9 == 0) goto LAB_00457ad0;
          *(int *)(param_1 + 0x1a2d4) = *(int *)(param_1 + 0x1a2d4) + sVar9;
          goto LAB_004578ac;
        }
LAB_00457af4:
        puVar6 = &DAT_00586990;
        local_6c8 = 0xd5cad3bd;
        goto LAB_00457364;
      }
      local_6c8 = 0xb3cdb5cf;
      local_6c4 = 0xf3ceedb4;
      local_6c0 = local_6c0 & 0xffffff00;
    }
LAB_00457474:
    pFVar10 = *(FILE **)(param_1 + 0x1a2cc);
    if (pFVar10 == (FILE *)0x0) goto LAB_00457488;
LAB_00457390:
    fclose(pFVar10);
    *(undefined4 *)(param_1 + 0x1a2cc) = 0;
    if (*(int *)(param_1 + 0x1a2d0) == 0) goto LAB_00457494;
LAB_004573ac:
    mem_free();
    *(undefined4 *)(param_1 + 0x1a2d0) = 0;
    *(undefined4 *)(param_1 + 0x1a2d4) = 0;
    snprintf(acStack_248,0x200,"/tmp/mnt/sda1/tmp/%s",uVar4);
    unlink(acStack_248);
    httpd_release_caches();
  }
  if (bVar2) {
    uVar4 = httpd_conn_close(param_1);
    return uVar4;
  }
LAB_004574dc:
  if (local_30 == 0) {
    pcVar13 = "true";
  }
  else {
    pcVar13 = "false";
  }
  uVar7 = snprintf(acStack_648,0x200,"{\"success\":%s,\"message\":\"%s\"}",pcVar13,&local_6c8);
  uVar11 = 0x1ff;
  if (uVar7 < 0x200) {
    uVar11 = uVar7;
  }
  uVar4 = httpd_cgi_ret(param_1,acStack_648,uVar11,4);
  return uVar4;
}

