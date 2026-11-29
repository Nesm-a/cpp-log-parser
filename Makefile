test:
	g++ -std=c++17 -Wall -DTESTING -o /tmp/logp_test parser.cpp && /tmp/logp_test

run:
	g++ -std=c++17 -o /tmp/logp parser.cpp && /tmp/logp < sample.log
