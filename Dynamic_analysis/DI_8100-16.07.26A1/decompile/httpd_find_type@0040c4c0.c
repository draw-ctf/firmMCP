/* 
 * Function: httpd_find_type 
 * Address: 0x40c4c0 
 * Callers: 0x410c48(httpd_send_file) 
 * Callees:  
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * httpd_find_type(char *param_1)

{
  char *pcVar1;
  
  pcVar1 = strrchr(param_1,0x2e);
  if (pcVar1 != (char *)0x0) {
    switch(pcVar1[1]) {
    case 'c':
      return PTR_s_text_css_005d10cc;
    case 'e':
    case 'o':
    case 'r':
      return PTR_s_application_octet_stream_005d10e8;
    case 'g':
      return PTR_s_image_gif_005d10d0;
    case 'j':
      if (pcVar1[2] != 'p') {
        return PTR_s_application_x_javascript_005d10d8;
      }
      return PTR_s_image_jpeg_005d10d4;
    case 's':
      if (pcVar1[2] == 'w') {
        return _DAT_005d10ec;
      }
      break;
    case 't':
      if (pcVar1[2] != 'a') {
        return PTR_s_text_plain_005d10dc;
      }
      return PTR_s_application_x_tar_005d10e4;
    case 'x':
      return PTR_s_text_xml_005d10c8;
    case 'z':
      return PTR_s_application_x_zip_compressed_005d10e0;
    }
  }
  return httpd_file_xtypes;
}

