# Jak uruchamiać z biblioteką do javy:

## Kompilacja biblioteki

W termunalu wpisać (linux):

    sh build.sh

Lub (podmień ręcznie ścierzki):
    g++ -shared -fPIC -O2 \
        -I"$JAVA_HOME/include" \
        -I"$JAVA_HOME/include/linux" \
        -I/home/piotr/put/object/oop-project/engine \
        /home/piotr/put/object/oop-project/engine/main.cpp \
        -o /home/piotr/put/object/oop-project/engine/libbridge.so


Przed uruchomieniem build.sh waro ustalić JAVA_HOME.

## Uruchamianie

Przy kompilacji javy dopisać:

    --enable-native-access=ALL-UNNAMED -Djava.library.path=./../engine

