// //////////////////////////////////////////////////////////////////////
// Import section
// //////////////////////////////////////////////////////////////////////
// STL
#include <cassert>
#include <memory>
// StdAir
#include <stdair/service/FacSupervisor.hpp>
// SimFQT
#include <simfqt/factory/FacSimfqtServiceContext.hpp>
#include <simfqt/service/SIMFQT_ServiceContext.hpp>

namespace SIMFQT {

  // //////////////////////////////////////////////////////////////////////
  FacSimfqtServiceContext::~FacSimfqtServiceContext() {
  }

  // //////////////////////////////////////////////////////////////////////
  FacSimfqtServiceContext& FacSimfqtServiceContext::instance() {
    static FacSimfqtServiceContext inst;
    static bool lRegistered =
      (stdair::FacSupervisor::instance().registerServiceFactory (&inst), true);
    (void) lRegistered;
    return inst;
  }

  // //////////////////////////////////////////////////////////////////////
  SIMFQT_ServiceContext& FacSimfqtServiceContext::create() {
    std::unique_ptr<SIMFQT_ServiceContext> aServiceContext_ptr (
      new SIMFQT_ServiceContext());
    SIMFQT_ServiceContext& lServiceContext = *aServiceContext_ptr;

    // The new object is added to the service pool
    _pool.push_back (std::move (aServiceContext_ptr));

    return lServiceContext;
  }

}
