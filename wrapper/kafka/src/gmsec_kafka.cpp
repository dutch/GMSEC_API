/*
 * Copyright 2007-2025 United States Government as represented by the
 * Administrator of The National Aeronautics and Space Administration.
 * No copyright is claimed in the United States under Title 17, U.S. Code.
 * All Rights Reserved.
 */

/**
 * @file gmsec_kafka.cpp
 *
 *  Definitions for dynamic loading of Kafka wrapper.
 */

#include <gmsec5/util/Log.h>
#include <gmsec5/Config.h>
#include <gmsec5/Status.h>
#include <gmsec5/internal/ConnectionInterface.h>
#include <sstream>
#include <librdkafka/rdkafkacpp.h>

#define GMSEC_KAFKA_API

using namespace gmsec::api5;
using namespace gmsec::api5::internal;

class KafkaConnection :
  public ConnectionInterface
{
  RdKafka::Conf* m_config;

public:
  KafkaConnection(Config const& config) :
    m_config(RdKafka::Conf::create(RdKafka::Conf::CONF_GLOBAL))
  {
  }

  virtual char const*
  getLibraryRootName() override
  {
    return "gmsec_kafka";
  }

  virtual char const*
  getLibraryVersion() override
  {
    return "0.1.0";
  }

  virtual char const*
  getMWInfo() override
  {
    std::ostringstream oss;
    oss << getLibraryRootName() << ": error";
    return oss.str().c_str();
  }

  virtual void
  mwConnect() override
  {
    GMSEC_ERROR << "Connecting...";
  }

  virtual void
  mwDisconnect() override
  {
    GMSEC_ERROR << "Disconnecting...";
  }

  virtual void
  mwSubscribe(char const* subject, Config const& config) override
  {
    GMSEC_ERROR << "Subscribing...";
  }

  virtual void
  mwUnsubscribe(char const* subject)
  {
    GMSEC_ERROR << "Unsubscribing...";
  }

  virtual void
  mwPublish(Message const& msg, Config const& config)
  {
    GMSEC_ERROR << "Publishing...";
  }

  virtual void
  mwRequest(Message const& request, std::string const& uniqueID) override
  {
    GMSEC_ERROR << "Requesting...";
  }

  virtual void
  mwReceive(Message*& msg, GMSEC_I32 timeout) override
  {
    GMSEC_ERROR << "Receiving...";
  }

  virtual std::string
  mwGetUniqueID() override
  {
    GMSEC_ERROR << "Getting unique ID...";
    return std::string("nothing");
  }
};

extern "C" {

GMSEC_KAFKA_API void
createConnection(const Config* config, ConnectionInterface** connIf,
                 Status* status)
{
  *connIf = NULL;

  if (status == NULL) {
    GMSEC_ERROR << "Status is NULL";
    return;
  }

  try {
    if (config) {
      *connIf = new KafkaConnection(*config);
    } else {
      status->set(MIDDLEWARE_ERROR, OTHER_ERROR_CODE,
                  "No Config object supplied");
    }
  } catch (std::exception& e) {
    status->set(MIDDLEWARE_ERROR, OTHER_ERROR_CODE, e.what());
  }
}

}
