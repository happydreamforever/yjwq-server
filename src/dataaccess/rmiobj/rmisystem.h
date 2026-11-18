#ifndef __RMISYSTEM_H__
#define __RMISYSTEM_H__

#include "rmi/rmibase.h"

class PublicNoticeList;
class CmdList;

class RMISystemObject : public rmi::RMIObject
{
public:
	RMISystemObject();
	virtual ~RMISystemObject();

	virtual void __free();
	virtual const char * __get_obj_id();

	static int __GetPublicNotice(TLVUnserializer &in_param, TLVSerializer *out_param);
	static int GetPublicNotice(PublicNoticeList *notice_list);

	static int __GetCmd(TLVUnserializer &in_param, TLVSerializer *out_param);
	static int GetCmd(char type, CmdList *cmd_list);
};

#endif
