#include "worldstatus2param.hpp"

#include "servercommon/servercommon.h"
#include "servercommon/struct/structcommon.h"

bool WorldStatus2Param::Serialize(TLVSerializer &outstream) const
{
	bool ret = false;

	{
		TLVSerializer cross_rand_activity_data;
		cross_rand_activity_data.Reset((char*)&cross_rand_activity_param, sizeof(cross_rand_activity_param));
		cross_rand_activity_data.MoveCurPos(sizeof(cross_rand_activity_param));

		ret = outstream.Push(cross_rand_activity_data);
		if (!ret) return false;
	}

	{
		TLVSerializer cross_rand_activity_big_data;
		cross_rand_activity_big_data.Reset((char*)&cross_rand_activity_big_param, sizeof(cross_rand_activity_big_param));
		cross_rand_activity_big_data.MoveCurPos(sizeof(cross_rand_activity_big_param));

		ret = outstream.Push(cross_rand_activity_big_data);
		if (!ret) return false;
	}

	{
		TLVSerializer wedding_data;
		wedding_data.Reset((char*)&wedding_param, sizeof(wedding_param));
		wedding_data.MoveCurPos(sizeof(wedding_param));

		ret = outstream.Push(wedding_data);
		if (!ret) return false;
	}

	{
		TLVSerializer cross_cloudpurchase_data;
		cross_cloudpurchase_data.Reset((char*)&cross_cloudpurchase_param, sizeof(cross_cloudpurchase_param));
		cross_cloudpurchase_data.MoveCurPos(sizeof(cross_cloudpurchase_param));

		ret = outstream.Push(cross_cloudpurchase_data);
		if (!ret) return false;
	}

	{
		TLVSerializer drop_log_list_data;
		drop_log_list_data.Reset((char*)&drop_log_list_param, sizeof(drop_log_list_param));
		drop_log_list_data.MoveCurPos(sizeof(drop_log_list_param));

		ret = outstream.Push(drop_log_list_data);
		if (!ret) return false;
	}

	{
		TLVSerializer rand_activity_data2;
		rand_activity_data2.Reset((char*)&rand_activity_param2, sizeof(rand_activity_param2));
		rand_activity_data2.MoveCurPos(sizeof(rand_activity_param2));

		ret = outstream.Push(rand_activity_data2);
		if (!ret) return false;
	}

	return ret;
}

bool WorldStatus2Param::Unserialize(TLVUnserializer &instream)
{
	bool ret = false;

	TLVUnserializer cross_rand_activity_data;
	{
		ret = instream.Pop(&cross_rand_activity_data);
		if (!ret) return false;

		if (cross_rand_activity_data.Size() <= sizeof(cross_rand_activity_param))
		{
			memcpy(&cross_rand_activity_param, cross_rand_activity_data.Ptr(), cross_rand_activity_data.Size());
		}
	}

	TLVUnserializer cross_rand_activity_big_data;
	{
		ret = instream.Pop(&cross_rand_activity_big_data);
		if (!ret) return false;

		if (cross_rand_activity_big_data.Size() <= sizeof(cross_rand_activity_big_param))
		{
			memcpy(&cross_rand_activity_big_param, cross_rand_activity_big_data.Ptr(), cross_rand_activity_big_data.Size());
		}
	}

	TLVUnserializer wedding_data;
	{
		ret = instream.Pop(&wedding_data);
		if (!ret) return false;

		if (wedding_data.Size() <= sizeof(wedding_param))
		{
			memcpy(&wedding_param, wedding_data.Ptr(), wedding_data.Size());
		}
	}

	TLVUnserializer cross_cloudpurchase_data;
	{
		ret = instream.Pop(&cross_cloudpurchase_data);
		if (!ret) return false;

		if (cross_cloudpurchase_data.Size() <= sizeof(cross_cloudpurchase_param))
		{
			memcpy(&cross_cloudpurchase_param, cross_cloudpurchase_data.Ptr(), cross_cloudpurchase_data.Size());
		}
	}

	TLVUnserializer drop_log_list_data;
	{
		ret = instream.Pop(&drop_log_list_data);
		if (!ret) return false;

		if (drop_log_list_data.Size() <= sizeof(drop_log_list_param))
		{
			memcpy(&drop_log_list_param, drop_log_list_data.Ptr(), drop_log_list_data.Size());
		}
	}

	{
		TLVUnserializer rand_activity_data2;

		ret = instream.Pop(&rand_activity_data2);
		if (!ret) return false;

		if (rand_activity_data2.Size() <= sizeof(rand_activity_param2))
		{
			memcpy(&rand_activity_param2, rand_activity_data2.Ptr(), rand_activity_data2.Size());
		}
	}

	return ret;
}

