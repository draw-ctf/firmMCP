/* 
 * Function: timeconvert 
 * Address: 0x4476f8 
 * Callers: 0x440f58(restore_usb_cgi), 0x4477d0(usersfile_cgi) 
 * Callees:  
 */

time_t timeconvert(char *param_1,tm *param_2)

{
  int iVar1;
  time_t tVar2;
  
  param_2->tm_sec = 0;
  param_2->tm_min = 0;
  param_2->tm_hour = 0;
  param_2->tm_mday = 0;
  param_2->tm_mon = 0;
  param_2->tm_year = 0;
  param_2->tm_wday = 0;
  param_2->tm_yday = 0;
  param_2->tm_isdst = 0;
  param_2->tm_gmtoff = 0;
  param_2->tm_zone = (char *)0x0;
  iVar1 = sscanf(param_1,"%d-%d-%d %d:%d",&param_2->tm_year,&param_2->tm_mon,&param_2->tm_mday,
                 &param_2->tm_hour,&param_2->tm_min);
  tVar2 = 0;
  if ((iVar1 == 5) && (0x76b < param_2->tm_year)) {
    param_2->tm_year = param_2->tm_year + -0x76c;
    param_2->tm_mon = param_2->tm_mon + -1;
    tVar2 = mktime(param_2);
  }
  return tVar2;
}

