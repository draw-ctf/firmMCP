/* 
 * Function: httpd_enable_write 
 * Address: 0x40e5a4 
 * Callers: 0x413864(httpd_poll) 
 * Callees: 0x40e2e4(httpd_send_continue), 0x41202c(httpd_release_caches), 0x4135d0(mem_free) 
 */

int httpd_enable_write(int param_1)

{
  int iVar1;
  ssize_t sVar2;
  size_t sVar3;
  size_t __n;
  
  if (*(char *)(param_1 + 0x1a) == '\x02') {
    sVar3 = *(size_t *)(param_1 + 0x1922c);
    if (0 < (int)sVar3) {
      if (*(FILE **)(param_1 + 0x192c4) != (FILE *)0x0) {
        __n = 0x1000 - *(int *)(param_1 + 0x1a2c8);
        if ((int)sVar3 < (int)__n) {
          __n = sVar3;
        }
        sVar3 = fread((void *)(*(int *)(param_1 + 0x1a2c8) + param_1 + 0x192c8),1,__n,
                      *(FILE **)(param_1 + 0x192c4));
        if ((int)sVar3 < 1) {
          fclose(*(FILE **)(param_1 + 0x192c4));
          *(undefined4 *)(param_1 + 0x1922c) = 0;
          *(undefined4 *)(param_1 + 0x192c4) = 0;
          httpd_release_caches();
        }
        else {
          *(size_t *)(param_1 + 0x1a2c8) = *(int *)(param_1 + 0x1a2c8) + sVar3;
        }
      }
      sVar2 = send(*(int *)(param_1 + 0x19240),(void *)(param_1 + 0x192c8),
                   *(size_t *)(param_1 + 0x1a2c8),0);
      *(int *)(param_1 + 0x1922c) = *(int *)(param_1 + 0x1922c) - sVar2;
      *(int *)(param_1 + 0x1a2c8) = *(int *)(param_1 + 0x1a2c8) - sVar2;
    }
    if (0 < *(int *)(param_1 + 0x1922c)) goto LAB_0040e608;
  }
  else {
    if ((0 < (int)*(size_t *)(param_1 + 0x1922c)) && (*(void **)(param_1 + 0x19224) != (void *)0x0))
    {
      sVar2 = send(*(int *)(param_1 + 0x19240),*(void **)(param_1 + 0x19224),
                   *(size_t *)(param_1 + 0x1922c),0);
      *(int *)(param_1 + 0x1922c) = *(int *)(param_1 + 0x1922c) - sVar2;
      *(int *)(param_1 + 0x19224) = *(int *)(param_1 + 0x19224) + sVar2;
    }
    if (0 < *(int *)(param_1 + 0x1922c)) goto LAB_0040e608;
    if (*(char *)(param_1 + 0x1a) == '\x01') {
      mem_free(*(undefined4 *)(param_1 + 0x19228));
      *(undefined4 *)(param_1 + 0x19228) = 0;
      *(undefined1 *)(param_1 + 0x1a) = 0;
    }
  }
  iVar1 = httpd_send_continue(param_1);
  if (iVar1 != 0) {
    return iVar1;
  }
LAB_0040e608:
  iVar1 = jiffies_get();
  mod_timer(param_1 + 0x19290,iVar1 + 5000);
  return 0;
}

