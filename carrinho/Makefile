CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
FONTES = main.cpp Loja.cpp Carrinho.cpp CarrinhoComum.cpp CarrinhoPremium.cpp Util.cpp
OBJETOS = $(FONTES:.cpp=.o)

carrinho: $(OBJETOS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJETOS)

%.o: %.cpp $(wildcard *.h)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJETOS) carrinho
