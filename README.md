# Jak uruchamiać z biblioteką do javy:

## Kompilacja biblioteki

W termunalu wpisać (linux):

    sh build.sh

Przed uruchomieniem build.sh waro ustalić JAVA_HOME.

## Uruchamianie

Przy kompilacji javy dopisać:

    --enable-native-access=ALL-UNNAMED -Djava.library.path=./../engine

