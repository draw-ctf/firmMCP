/* 
 * Function: GetDateString 
 * Address: 0x40e7fc 
 * Callers: 0x40e9d0(httpd_send_big_file), 0x40ef18(httpd_start) 
 * Callees:  
 */

char * GetDateString(char *param_1,time_t *param_2)

{
  undefined *puVar1;
  tm *ptVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined4 *puVar6;
  undefined **ppuVar7;
  undefined *local_60 [4];
  undefined *local_50;
  undefined *local_4c;
  undefined *local_48;
  undefined4 local_40 [12];
  time_t atStack_10 [2];
  
  local_60[0] = PTR_DAT_005cfb18;
  local_60[1] = PTR_DAT_005cfb1c;
  local_60[2] = PTR_DAT_005cfb20;
  local_60[3] = PTR_DAT_005cfb24;
  local_48 = PTR_DAT_005cfb30;
  local_50 = PTR_DAT_005cfb28;
  local_4c = PTR_DAT_005cfb2c;
  ppuVar7 = &PTR_DAT_005cfb34;
  puVar6 = local_40;
  do {
    puVar1 = *ppuVar7;
    puVar3 = ppuVar7[1];
    puVar4 = ppuVar7[2];
    puVar5 = ppuVar7[3];
    ppuVar7 = ppuVar7 + 4;
    *puVar6 = puVar1;
    puVar6[1] = puVar3;
    puVar6[2] = puVar4;
    puVar6[3] = puVar5;
    puVar6 = puVar6 + 4;
  } while (ppuVar7 != (undefined **)&DAT_005cfb64);
  if (param_2 != (time_t *)0x0) {
    ptVar2 = gmtime(param_2);
    sprintf(param_1,"%s, %02d %s %d %02d:%02d:%02d GMT",local_60[ptVar2->tm_wday],ptVar2->tm_mday,
            local_40[ptVar2->tm_mon],ptVar2->tm_year + 0x76c,ptVar2->tm_hour,ptVar2->tm_min,
            ptVar2->tm_sec);
    return param_1;
  }
  time(atStack_10);
  ptVar2 = gmtime(atStack_10);
  sprintf(param_1,"%s, %02d %s %d %02d:%02d:%02d GMT",local_60[ptVar2->tm_wday],ptVar2->tm_mday,
          local_40[ptVar2->tm_mon],ptVar2->tm_year + 0x76c,ptVar2->tm_hour,ptVar2->tm_min,
          ptVar2->tm_sec);
  return param_1;
}

