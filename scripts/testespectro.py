from ctypes import *
import time
import numpy as np
import matplotlib.pyplot as plt

from lantz.core.foreign import LibraryDriver
from lantz import Action
from lantz import Feat, DictFeat
from lantz import Q_


class spectrometer(LibraryDriver):
    LIBRARY_NAME = 'bwtekusb.dll'
    def __init__(self,channel):
        super(spectrometer,self).__init__(library_name=self.LIBRARY_NAME)
        self.channel = c_int(channel)
        self.intTime = 0*Q_('ms')

    @Action()
    def initDevice(self):
        return self.lib.InitDevices()

    @Action()
    def readEEPROM(self,filename):
        filename = c_wchar_p(filename)
        self.lib.bwtekReadEEPROMUSB(filename,self.channel)

    @Action()
    def testUSB(self):
        nTiming = c_int(1)
        nPixelNo = c_int(2048)
        nInputMode = c_int(1)
        return self.lib.bwtekTestUSB(nTiming,nPixelNo,nInputMode,self.channel)

    @Feat(units='ms', limits=(5, 65535))
    def integrationTime(self):
        return self.intTime

    @integrationTime.setter
    def integrationTime(self, time):
        time = c_long(int(time))  # Time in microseconds
        print(time.value)
        self.intTime = time.value*Q_('ms')
        self.lib.bwtekSetTimeUSB(time, self.channel)

    @Action()
    def close(self):
        self.lib.bwtekCloseUSB(self.channel)

    @Action()
    def dataReadUSB(self):
        arrT = c_ushort * 2048
        arr = arrT()
        self.lib.bwtekDataReadUSB(0, byref(arr), self.channel)
        return np.array(arr)
        

if __name__ == '__main__':
    data = np.array([])

    with spectrometer(0) as inst:
        inst.initDevice()
        # inst.readEEPROM("test.dat")
        # print('EEPROM read')
        # print('Test USB: %s' % inst.testUSB())
        inst.testUSB()
        inst.integrationTime = 1*Q_('s')
        # print(inst.integrationTime)
        data = inst.dataReadUSB()
        time.sleep(0.1)
        inst.close()
    
    print(data)
    plt.plot(np.linspace(0, 2048, 2048), data)
    plt.show(block=False)

    input()