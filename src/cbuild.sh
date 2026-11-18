############################################################
#
# arpg cbuild 2013-6-22 9:32:47
#
############################################################


# lib目录
LIB_ENGINE_DIR="../../engine_lib"
MYSQL_DIR="../3rdpart/mysqlconnector/v64_linux"

# publish目录
OUTPUT_LIB_DIR="../install/lib"
OUTPUT_EXE_DIR="../install/exe"

# 工程文件输出目录
LINUX_PROJ_DIR=linuxproject

# 编译版本
VERSION="Debug"

if [ "$1" == "debug" ];then
        OUTPUT_LIB_DIR+="_debug"
        OUTPUT_EXE_DIR+="_debug"
        LIB_ENGINE_DIR+="_debug"
        VERSION="Debug"
elif [ "$1" == "release" ];then
        OUTPUT_LIB_DIR+="_release"
        OUTPUT_EXE_DIR+="_release"
        LIB_ENGINE_DIR+="_release"
        VERSION="Release"
else
        echo '参数无效 debug 或 release'
        exit
fi

# 开始
echo -e '==> build start ...'

# 准备目录
echo -e '==> prepare output directory ...'
mkdir -p $OUTPUT_LIB_DIR
mkdir -p $OUTPUT_EXE_DIR


# lib 先拷到publish目录
echo -e '==> copy lib files to '$OUTPUT_LIB_DIR

/bin/cp -v $LIB_ENGINE_DIR/*.so* $OUTPUT_LIB_DIR
/bin/cp -v $MYSQL_DIR/lib/libmysql.so.16 $OUTPUT_LIB_DIR


# make it
echo -e '\n==> make ...\n'

if [ "$2" == "rebuild" ];then
   #rm -f CMakeCache.txt
   #rm -rf CMakeFiles
   #rm -f Makefile
   #rm -rf ./temp_$1
   rm -fr $LINUX_PROJ_DIR
fi

echo [PRE_BUILD] Update compileversion for gameworld
touch ./gameworld/compileversion.cpp

mkdir -p $LINUX_PROJ_DIR
cd $LINUX_PROJ_DIR
scl enable devtoolset-4 "cmake -DCMAKE_BUILD_TYPE=$VERSION .."

# Begin to compile
echo -e "\n\033[32m[  0%] Here we go, have a cup of coffee and happy compiling :)\033[0m\n"
sleep 3

if [ "$2" == ".." ];then
	time make -j8|grep 'warning|error'
else
	time make -j8
fi

echo -e '\n==> make finish !'
cd ..

# revision 记录到 publish目录
src_revision=`svn info |grep -E "^(Revision|版本):"| awk 'BEGIN{FS=": "} {print $2}'`
echo $src_revision > $OUTPUT_EXE_DIR/$1"_version"

echo -e '==> source revision : '$src_revision

# finish
echo -e '==> cbuild finish.\n'
