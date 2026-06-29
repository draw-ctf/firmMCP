/* 
 * Function: getWscStatusStr 
 * Address: 0x47e1fc 
 * Callers:  
 * Callees:  
 */

char * getWscStatusStr(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    return "Not used";
  case 1:
    return "Idle";
  case 2:
    return "WSC Fail";
  case 3:
    return "Start WSC Process";
  case 4:
    return "Received EAPOL-Start";
  case 5:
    return "Sending EAP-Req(ID)";
  case 6:
    return "Receive EAP-Rsp(ID)";
  case 7:
    return "Receive EAP-Req with wrong WSC SMI Vendor Id";
  case 8:
    return "Receive EAPReq with wrong WSC Vendor Type";
  case 9:
    return "Sending EAP-Req(WSC_START)";
  case 10:
    return "Send M1";
  case 0xb:
    return "Received M1";
  case 0xc:
    return "Send M2";
  case 0xd:
    return "Received M2";
  case 0xe:
    return "Received M2D";
  case 0xf:
    return "Send M3";
  case 0x10:
    return "Received M3";
  case 0x11:
    return "Send M4";
  case 0x12:
    return "Received M4";
  case 0x13:
    return "Send M5";
  case 0x14:
    return "Received M5";
  case 0x15:
    return "Send M6";
  case 0x16:
    return "Received M6";
  case 0x17:
    return "Send M7";
  case 0x18:
    return "Received M7";
  case 0x19:
    return "Send M8";
  case 0x1a:
    return "Received M8";
  case 0x1b:
    return "Processing EAP Response (ACK)";
  case 0x1c:
    return "Processing EAP Request (Done)";
  case 0x1d:
    return "Processing EAP Response (Done)";
  case 0x1e:
    return "Sending EAP-Fail";
  case 0x1f:
    return "WSC_ERROR_HASH_FAIL";
  case 0x20:
    return "WSC_ERROR_HMAC_FAIL";
  case 0x21:
    return "WSC_ERROR_DEV_PWD_AUTH_FAIL";
  case 0x22:
    return "Configured";
  case 0x23:
    return "SCAN AP";
  case 0x24:
    return "EAPOL START SENT";
  case 0x25:
    return "WSC_EAP_RSP_DONE_SENT";
  case 0x26:
    return "WAIT PINCODE";
  case 0x27:
    return "WSC_START_ASSOC";
  case 0x28:
  case 0x29:
  case 0x2a:
  case 0x2b:
  case 0x2c:
  case 0x2d:
  case 0x2e:
  case 0x2f:
  case 0x30:
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
  case 0x3a:
  case 0x3b:
  case 0x3c:
  case 0x3d:
  case 0x3e:
  case 0x3f:
  case 0x40:
  case 0x41:
  case 0x42:
  case 0x43:
  case 0x44:
  case 0x45:
  case 0x46:
  case 0x47:
  case 0x48:
  case 0x49:
  case 0x4a:
  case 0x4b:
  case 0x4c:
  case 0x4d:
  case 0x4e:
  case 0x4f:
  case 0x50:
  case 0x51:
  case 0x52:
  case 0x53:
  case 0x54:
  case 0x55:
  case 0x56:
  case 0x57:
  case 0x58:
  case 0x59:
  case 0x5a:
  case 0x5b:
  case 0x5c:
  case 0x5d:
  case 0x5e:
  case 0x5f:
  case 0x60:
  case 0x61:
  case 0x62:
  case 99:
  case 100:
  case 0x65:
  case 0x66:
  case 0x67:
  case 0x68:
  case 0x69:
  case 0x6a:
  case 0x6b:
  case 0x6c:
  case 0x6d:
  case 0x6e:
  case 0x6f:
  case 0x70:
  case 0x71:
  case 0x72:
  case 0x73:
  case 0x74:
  case 0x75:
  case 0x76:
  case 0x77:
  case 0x78:
  case 0x79:
  case 0x7a:
  case 0x7b:
  case 0x7c:
  case 0x7d:
  case 0x7e:
  case 0x7f:
  case 0x80:
  case 0x81:
  case 0x82:
  case 0x83:
  case 0x84:
  case 0x85:
  case 0x86:
  case 0x87:
  case 0x88:
  case 0x89:
  case 0x8a:
  case 0x8b:
  case 0x8c:
  case 0x8d:
  case 0x8e:
  case 0x8f:
  case 0x90:
  case 0x91:
  case 0x92:
  case 0x93:
  case 0x94:
  case 0x95:
  case 0x96:
  case 0x97:
  case 0x98:
  case 0x99:
  case 0x9a:
  case 0x9b:
  case 0x9c:
  case 0x9d:
  case 0x9e:
  case 0x9f:
  case 0xa0:
  case 0xa1:
  case 0xa2:
  case 0xa3:
  case 0xa4:
  case 0xa5:
  case 0xa6:
  case 0xa7:
  case 0xa8:
  case 0xa9:
  case 0xaa:
  case 0xab:
  case 0xac:
  case 0xad:
  case 0xae:
  case 0xaf:
  case 0xb0:
  case 0xb1:
  case 0xb2:
  case 0xb3:
  case 0xb4:
  case 0xb5:
  case 0xb6:
  case 0xb7:
  case 0xb8:
  case 0xb9:
  case 0xba:
  case 0xbb:
  case 0xbc:
  case 0xbd:
  case 0xbe:
  case 0xbf:
  case 0xc0:
  case 0xc1:
  case 0xc2:
  case 0xc3:
  case 0xc4:
  case 0xc5:
  case 0xc6:
  case 199:
  case 200:
  case 0xc9:
  case 0xca:
  case 0xcb:
  case 0xcc:
  case 0xcd:
  case 0xce:
  case 0xcf:
  case 0xd0:
  case 0xd1:
  case 0xd2:
  case 0xd3:
  case 0xd4:
  case 0xd5:
  case 0xd6:
  case 0xd7:
  case 0xd8:
  case 0xd9:
  case 0xda:
  case 0xdb:
  case 0xdc:
  case 0xdd:
  case 0xde:
  case 0xdf:
  case 0xe0:
  case 0xe1:
  case 0xe2:
  case 0xe3:
  case 0xe4:
  case 0xe5:
  case 0xe6:
  case 0xe7:
  case 0xe8:
  case 0xe9:
  case 0xea:
  case 0xeb:
  case 0xec:
  case 0xed:
  case 0xee:
  case 0xef:
  case 0xf0:
  case 0xf1:
  case 0xf2:
  case 0xf3:
  case 0xf4:
  case 0xf5:
  case 0xf6:
  case 0xf7:
  case 0xf8:
  case 0xf9:
  case 0xfa:
  case 0xfb:
  case 0xfc:
  case 0xfd:
  case 0xfe:
  case 0xff:
  case 0x100:
    break;
  case 0x101:
    return "PBC:TOO MANY AP";
  case 0x102:
    return "PBC:NO AP";
  case 0x103:
    return "EAP_FAIL_RECEIVED";
  case 0x104:
    return "EAP_NONCE_MISMATCH";
  case 0x105:
    return "EAP_INVALID_DATA";
  case 0x106:
    return "PASSWORD_MISMATCH";
  case 0x107:
    return "EAP_REQ_WRONG_SMI";
  case 0x108:
    return "EAP_REQ_WRONG_VENDOR_TYPE";
  case 0x109:
    return "PBC_SESSION_OVERLAP";
  }
  return "Unknown";
}

