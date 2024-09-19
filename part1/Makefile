build:
	mkdir -p out
	g++ client.cpp helper.cpp -o ./out/client
	g++ server.cpp helper.cpp -o ./out/server

run:
	( ./out/server | tee temp.txt ) & (./out/client | tee client_temp.txt ) 

clear: 
	rm -f ./out/server
	rm -f ./out/client
	rm -f output.txt
	rm -rf out
