all: serveurUDP clientUDP

serveurUDP: serveurUDP.c commun.h
	gcc -o serveurUDP serveurUDP.c

clientUDP: clientUDP.c commun.h
	gcc -o clientUDP clientUDP.c

clean:
	rm -f serveurUDP clientUDP
