#  Unit tests. Build and run with:
#    cd tests && qmake && make check
#  Each test is a separate binary built with AddressSanitizer/LeakSanitizer,
#  so memory errors and leaks fail the run.

TEMPLATE = subdirs
SUBDIRS += \
	tst_propertycopy.pro \
	tst_multilinetext.pro
