build:
	mkdir -p out
	g++ client_part2.cpp helper.cpp -o ./out/client
	g++ server_part2.cpp helper.cpp -o ./out/server

run:
	( ./out/server | tee a.txt) & (./out/client | tee b.txt) && fg
server:
	./out/server
client:
	./out/client
clear: 
	rm -f ./out/server
	rm -f ./out/client
	rm -f output.txt
	rm -rf out
