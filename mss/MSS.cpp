
#include "sparta/utils/SpartaAssert.hpp"
#include "sparta/utils/LogUtils.hpp"

#include "MSS.hpp"

namespace olympia_mss
{
    const char MSS::name[] = "mss";

    ////////////////////////////////////////////////////////////////////////////////
    // Constructor
    ////////////////////////////////////////////////////////////////////////////////

    MSS::MSS(sparta::TreeNode *node, const MSSParameterSet *p) :
        sparta::Unit(node)
    {
        in_mss_req_sync_.registerConsumerHandler
            (CREATE_SPARTA_HANDLER_WITH_DATA(MSS, getReqFromBIU_, olympia::MemoryAccessInfoPtr));
        in_mss_req_sync_.setPortDelay(static_cast<sparta::Clock::Cycle>(1));

        std::vector<MappedDevice> mapped_devices = p->mapped_devices;

        for (const auto & device : mapped_devices)
        {
            const std::string out_port_name = "out_" + device.device_name + "_req";

            std::unique_ptr<GenericDeviceHandler> new_device(
                new GenericDeviceHandler(device.start_addr, device.size,
                                         &unit_port_set_, out_port_name, getClock()));

            std::string in_port_name = "in_" + device.device_name + "_resonse";
            in_device_ack_sync_.emplace_back(
                new sparta::SyncInPort<bool>(&unit_port_set_, in_port_name, getClock()));

            DLOG("Constructed device " << device.device_name << " at range "
                 << HEX16(device.start_addr) << " - " << HEX16(device.start_addr + device.size));

            mapped_devices_.emplace_back(std::move(new_device));
        }

        ILOG("MSS construct: #" << node->getGroupIdx());
    }

    // Bind the GenericSoCDevice
    void MSS::bindSoCDevice(GenericSoCDevice * dev)
    {
        bool bound = false;
        for (auto mapped_device : mapped_devices_)
        {
            sparta_assert(false == bound,
                          "Device already bound: " << dev->getName());

            if(mapped_device->getName() == dev->getName())
            {
                mapped_device->getOutRequestPort()->bind(dev->getInRequestPort());
                dev->getOutResponsePort()->bind(&in_mss_req_sync_);
                bound = true;
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////////
    // Callbacks
    ////////////////////////////////////////////////////////////////////////////////

    // Receive new MSS request from BIU
    void MSS::getReqFromBIU_(const olympia::MemoryAccessInfoPtr & memory_access_info_ptr)
    {
        sparta_assert((memory_access_info_ptr != nullptr), "MSS is not handling a valid request!");

        // Handle MSS request event can only be scheduled when MMS is not busy
        if (!mss_busy_)
        {
            mss_busy_ = true;

            const auto & req = biu_req_queue_.front();
            const uint64_t addr = req->getPhyAddr();

            bool routed = false;
            for (size_t i = 0; i < mapped_devices_.size(); ++i)
            {
                const auto & device = mapped_devices_[i];
                if (addr >= device.addr && addr < device.addr + device.size)
                {
                    out_device_req_sync_[i]->send(req, biu_latency_);
                    ILOG("BIU request sent to " << device.device_name << "! Addr: 0x" << std::hex
                         << addr);
                    routed = true;
                    break;
                }
            }
            ev_handle_mss_req_.schedule(mss_latency_);
        }
        else {
            // Assumption: MSS can handle a single request each time
            sparta_assert(false, "MSS can never receive requests from BIU when it's busy!");
        }

        ILOG("MSS is busy servicing your request..");
    }

    // Handle MSS request
    void MSS::handleMSSReq_()
    {
        mss_busy_ = false;
        out_mss_ack_sync_.send(true);

        ILOG("MSS is done!");
    }

    // Bind a generic SoC device to the proxy class
    void MSS::

}
