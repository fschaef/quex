
TESTS = \
		simple-queue.exe \
        repetition_n-distinct.exe \
        repetition_n-union.exe \

ENGINE = Simple/Simple.cpp

all: $(TESTS)

CC = g++ -ggdb -Wall -Werror \
	 -DQUEX_SETTING_TOKEN_QUEUE_SIZE_EXT=3 \
	 -DQUEX_SETTING_TOKEN_QUEUE_SAFETY_BORDER_EXT=0 \
	 -DQUEX_OPTION_ASSERTS_WARNING_MESSAGE_DISABLED_EXT 

hwut-info:
	@echo $(TESTS) 

simple-queue.exe: lexer.cpp  token.qx send-via-name.qx
	quex --cbm -i token.qx send-via-name.qx -o Simple --suppress 15 --nts
	$(CC) -I. lexer.cpp $(ENGINE) -o $@

error-none: token-repetition_n-none.qx send-repeated.qx
	quex --cbm -i $^ -o Simple --suppress 15 --nts

error-bad: token-repetition_n-bad.qx send-repeated.qx
	quex --cbm -i $^ -o Simple --suppress 15 --nts

repetition_n-distinct.exe: token-repetition_n-distinct.qx send-repeated.qx
	quex --cbm -i $^ -o Simple --suppress 15 --nts --debug-exception
	$(CC) -I. lexer.cpp $(ENGINE) -o $@ -DUNIT_TEST_REPETITION_N_MEMBER_TYPE='"distinct"'

repetition_n-union.exe: token-repetition_n-union.qx send-repeated.qx
	quex --cbm -i $^ -o Simple --suppress 15 --nts --debug-exception
	$(CC) -I. lexer.cpp $(ENGINE) -o $@ -DUNIT_TEST_REPETITION_N_MEMBER_TYPE='"union"'

%.E: %.cpp
	$(CC) -E -I$(QUEX_PATH) $< -o $@

%.o: %.cpp

clean:
	rm -rf Simple*
	rm -rf $(TESTS)
	rm -rf *.o
