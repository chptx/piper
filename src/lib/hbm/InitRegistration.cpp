#include "InitRegistration.h"

#include "ReaderLSDyna.h"

void piper::hbm::Register() {
	// READER
	static Registrar<IReader, ReaderLSDyna, FE_FORMAT> registrarReaderLSDyna(FE_FORMAT::LS_DYNA);
}