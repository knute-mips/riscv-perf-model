
#include "GenericSoCDevice.hpp"

namespace olympia_mss
{
    const char GenericSoCDevice::name[] = "generic_soc_device";

    GenericSoCDevice::GenericSoCDevice(sparta::TreeNode *node,
                                       const GenericSoCDeviceParameterSet * params) :
        sparta::Unit(node),
        max_outstanding_transactions_(params->max_outstanding_transactions),
        respond_latency_(params->respond_latency),
        in_req_sync_(&unit_port_set_, "in_" + getName() + "_req_sync", getClock()),
        out_ack_sync_(&unit_port_set_, "out_" + getName() + "_ack_sync", getClock())

    {
        in_req_sync_.registerConsumerHandler(
            CREATE_SPARTA_HANDLER_WITH_DATA(GenericSoCDevice, handleReq_, olympia::MemoryAccessInfoPtr));
    }

    void GenericSoCDevice::handleReq_(const olympia::MemoryAccessInfoPtr & req)
    {
        ILOG(getName() << " received request for addr 0x" << std::hex << req->getPhyAddr());
        out_ack_sync_.send(true, respond_latency_);
    }
}
