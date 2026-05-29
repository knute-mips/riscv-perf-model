#pragma once

#include "../core/MemoryAccessInfo.hpp"

#include "sparta/simulation/Unit.hpp"
#include "sparta/ports/SyncPort.hpp"

namespace olympia_mss
{
    /**
     * @class GenericSoCDevice
     * @brief Generic SoC Device that represents a device in the SoC
     *        with generic principles of behavior
     *
     * This class represents a generic SoC Device.  The behaviors of
     * such a device include:
     *   - Number of outstanding transactions that it can accept
     *   - The latency of the acknowledgment for each request made
     */
    class GenericSoCDevice : public sparta::Unit
    {
    public:
        class GenericSoCDeviceParameterSet : public sparta::ParameterSet
        {
        public:
            GenericSoCDeviceParameterSet(sparta::TreeNode* n) : sparta::ParameterSet(n)
            {}

            PARAMETER(uint32_t, max_outstanding_transactions, 1,
                      "Maximum transactions this device can accept")
            PARAMETER(uint32_t, respond_latency, 1,
                      "Maximum transactions this device can accept")
        };

        GenericSoCDevice(sparta::TreeNode *node, const GenericSoCDeviceParameterSet *p);

        sparta::Port * getInPort() { return &in_req_; }

        static const char name[];

    private:
        //! Parameters
        const uint32_t max_outstanding_transactions_;
        const uint32_t respond_latency_;

        //! Input port for memory access requests from the MSS
        sparta::SyncInPort<olympia::MemoryAccessInfoPtr> in_req_;

        //! Output port for finished requests back to the MSS
        sparta::SyncOutPort<olympia::MemoryAccessInfoPtr> out_response_;

        //! Callback on in requests
        void handleReq_(const olympia::MemoryAccessInfoPtr &req);
    };

    using GenericSoCDeviceFactory =
        sparta::ResourceFactory<GenericSoCDevice,
                                GenericSoCDevice::GenericSoCDeviceParameterSet>;
}
