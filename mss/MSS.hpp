
#pragma once

#include "sparta/ports/PortSet.hpp"
#include "sparta/ports/SignalPort.hpp"
#include "sparta/ports/DataPort.hpp"
#include "sparta/events/EventSet.hpp"
#include "sparta/events/UniqueEvent.hpp"
#include "sparta/simulation/Unit.hpp"
#include "sparta/simulation/ParameterSet.hpp"
#include "sparta/simulation/TreeNode.hpp"
#include "sparta/collection/Collectable.hpp"
#include "sparta/events/StartupEvent.hpp"
#include "sparta/ports/SyncPort.hpp"
#include "sparta/resources/Pipe.hpp"

#include "MemoryAccessInfo.hpp"
#include "CoreTypes.hpp"
#include "FlushManager.hpp"

namespace olympia_mss
{
    class MSS : public sparta::Unit
    {
    public:
        //! Parameters for MSS model
        class MSSParameterSet : public sparta::ParameterSet
        {
            // Create 1G of dram as a default
            const std::vector<MappedDevice> default_device{{0x0, 0x40000000, "dram"}};

        public:
            // Constructor for MSSParameterSet
            MSSParameterSet(sparta::TreeNode* n):
                sparta::ParameterSet(n)
            { }

            PARAMETER(std::vector<MappedDevice>, mapped_devices, default_device,
                      R"(JSON-like list of Mapped Devices in simulation.
Example:
    -p top.*.mss.mapped_devices "[[0x40000000, 0x1000, 96, 0, \"i2c\"]]"

           // Start address 0x40000000
           // Size is 0x1000 bytes
           // Respond latency is 96 cycles (based on associated clock)
           // Maximum number of outstanding transactions, 0 is infinite
           // The name of the component, i2c
)")
        };

        // Constructor for MSS
        // node parameter is the node that represent the MSS and p is the MSS parameter set
        MSS(sparta::TreeNode* node, const MSSParameterSet* p);

        // name of this resource.
        static const char name[];

        ////////////////////////////////////////////////////////////////////////////////
        // Type Name/Alias Declaration
        ////////////////////////////////////////////////////////////////////////////////

        //! Bind the given SoC Device to the internal ports of the MSS
        void bindSoCDevice(GenericSoCDevice * dev);

    private:
        ////////////////////////////////////////////////////////////////////////////////
        // Input Ports
        ////////////////////////////////////////////////////////////////////////////////

        sparta::SyncInPort<olympia::MemoryAccessInfoPtr> in_mss_req_sync_
            {&unit_port_set_, "in_mss_req_sync", getClock()};

        ////////////////////////////////////////////////////////////////////////////////
        // Internal States
        ////////////////////////////////////////////////////////////////////////////////
        bool mss_busy_ = false;

        ////////////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////////////

        // Event to handle MSS request from BIU
        sparta::UniqueEvent<> ev_handle_mss_req_
            {&unit_event_set_, "handle_mss_req", CREATE_SPARTA_HANDLER(MSS, handleMSSreq_)};

        ////////////////////////////////////////////////////////////////////////////////
        // Callbacks
        ////////////////////////////////////////////////////////////////////////////////

        // Receive new MSS request from BIU
        void getReqFromBIU_(const olympia::MemoryAccessInfoPtr &);

        // Handle MSS request
        void handleMSSReq_();

        ////////////////////////////////////////////////////////////////////////////////
        // Mapped Devices
        ////////////////////////////////////////////////////////////////////////////////

        struct GenericDeviceHandler
        {
        public:
            template<typename... PortArgs>
            GenericDeviceHandler(uint64_t start_addr, uint32_t size,
                                 const std::string & name, PortArgs...pargs) :
                start_addr_(start_addr),
                size_(size),
                name_(name),
                out_request_(pargs...)
            {
            }

            constexpr bool contains(uint64_t address) const {
                return (address > start_addr_) and (address < (start_addr_ + size));
            }

            void sendRequest(const olympia::MemoryAccessInfoPtr & req) {
                out_request_->send(req);
            }

            void getName() const { return name_; }

            sparta::Port * getOutPort() { return &out_request_; }

        private:
            const uint64_t start_addr_;
            const uint32_t size_;
            const std::string name_;

            sparta::SyncOutPort<olympia::MemoryAccessInfoPtr> out_request_;
            sparta::SyncInPort<olympia::MemoryAccessInfoPtr> in_dev_request_;
        };

        std::vector<std::unique_ptr<GenericDeviceHandler>> mapped_devices_;
    };

}
