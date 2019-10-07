br_scan:
	quex --cbm -i scan.qx -o br_scan \
		 --token-class-file token.h --token-id-prefix BR_TKN_ \
		 --foreign-token-id-file gramma.h --token-class blackray::Token \
		 --debug-exception  --token-id-type uint32_t

all \
check: br_scan
	g++ -Wall -Werror br_scan/br_scan.cpp example.cpp \
		-I. \
		-DQUEX_OPTION_ASSERTS_WARNING_MESSAGE_DISABLED_EXT \
		-o check 

mixMemberAssignWithManualTokenClass:
	quex --cbm -i scan-error.qx -o br_scan --token-class-file token.h --token-id-prefix BR_TKN_ --foreign-token-id-file gramma.h --token-class blackray::Token --token-id-type uint32_t

tokenTypeAlongWithManualTokenClass:
	quex --cbm -i CppDefault.qx scan.qx -o br_scan --token-class-file token.h --token-id-prefix BR_TKN_ --foreign-token-id-file gramma.h --token-class blackray::Token --token-id-type uint32_t

tokenTypeWithoutTokenClassSpecification:
	quex --cbm -i scan.qx -o br_scan --token-class-file token.h --token-id-prefix BR_TKN_ --foreign-token-id-file gramma.h --token-id-type uint32_t

clean:
	rm -rf check check tmp.txt br_scan*

