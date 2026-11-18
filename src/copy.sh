
if [ $1 != "debug" || $1 != "release"];then
		
fi

cp -f ./gameworld/EXEgameworld_$1 ../install/exe_debug 
cp -f ./globalserver/EXEglobalserver_$1 ../install/exe_debug 
cp -f ./loginserver/EXEloginserver_$1 ../install/exe_debug 
cp -f ./gateway/EXEgateway_$1 ../install/exe_debug 
cp -f ./dataaccess/EXEdataaccess_$1 ../install/exe_debug 
cp -f ./chatserver/EXEchatserver_$1 ../install/exe_debug 






             





 