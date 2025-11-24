# Copyright 2007-2025 United States Government as represented by the
# Administrator of The National Aeronautics and Space Administration.
# No copyright is claimed in the United States under Title 17, U.S. Code.
# All Rights Reserved.


#	Makefile - Kafka

GMSEC_API_HOME = ../..

include $(GMSEC_API_HOME)/config/$(GMSEC_PLATFORM)

LIBROOTNAME  = gmsec_kafka

TARGET       = lib$(LIBROOTNAME).$(SHLIB_EXT)

OBJDIR       = ./src

LOCAL_DEFS   = -DGMSEC_LIBROOTNAME=$(LIBROOTNAME)

KAFKA_INCS  != pkg-config --cflags rdkafka++

LOCAL_INCS   = -I./include \
               $(KAFKA_INCS)

CXXFLAGS    += $(LOCAL_DEFS) $(LOCAL_INCS)

KAFKA_LIBS  != pkg-config --libs rdkafka++

LDFLAGS     += $(KAFKA_LIBS)

SRCDIR       = ./src

OBJECTS      = $(OBJDIR)/gmsec_kafka.o

.PHONY: default clean

default: clean library

library: $(BINDIR)/$(TARGET)

clean:
	$(RM) $(OBJECTS)
	$(RM) $(OBJDIR)/*.gcda $(OBJDIR)/*.gcno
	$(RM) $(BINDIR)/$(TARGET)

$(BINDIR)/$(TARGET): $(OBJECTS)
	$(DLINK) $(OBJECTS) $(LDFLAGS) -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) -c $(API_CXXFLAGS) $< -o $@
