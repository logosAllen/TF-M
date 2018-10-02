# Secure IRQ handling user guide

The ARMv8-M Architecture makes it possible, to configure interrupts to target
secure state.

TF-M makes it possible to declare IRQ handler functions in secure partitions,
and assign them to IRQs. If an interrupt occurs, that targets secure state and
it has a handler function assigned in a partition, then TF-M calls that handler
function, with the isolation level determined by TFM_LVL define.

By default TF-M sets up interrupts to target NS state. To configure an interrupt
to target secure state and assign a handler to it the manifest of the partition
have to be edited.

See the following example:
``` yaml
{
  "name": "...",
  "tfm_partition_name": "...",
  "type": "SECURE",

  ...

  "tfm_irq_handlers": [
    {
      "tfm_irq_number": "5",
      "tfm_irq_name": "DUALTIMER_Handler",
      "tfm_irq_priority": 96,
      "tfm_irq_handler": "partition_dual_timer_irq_handler"
    },
    {
      "tfm_irq_number": "4",
      "tfm_irq_name": "TIMER1_Handler",
      "tfm_irq_priority": 64,
      "tfm_irq_handler": "partition_timer_1_irq_handler"
    }
  ],

  ...

}
```

To set up a handler in a partition, the `tfm_irq_handlers` node have to be
added. A single secure partition can have handlers registered for multiple IRQs,
in this case the list `tfm_irq_handlers` has multiple elements in it.

An IRQ handler is defined by the following nodes:
* `tfm_irq_number`: The number of the IRQ.
* `tfm_irq_name`: The name of the privileged IRQ handler. This have to be the
  same name that is set in the secure startup assembly file for this IRQ.
* `tfm_irq_priority`: The priority of the IRQ. This number have to be in the
  range [0-255] inclusive. Please note that some of the less significant bits of
  this value might be dropped based on the number of priority bits implemented
  in the platform.
* `tfm_irq_handler`: The name of the IRQ handler defined in the partition

If an IRQ handler is registered, TF-M will:
* Set the IRQ with number `tfm_irq_number` to target secure state
* Set the priority of IRQ with number `tfm_irq_number` to `tfm_irq_priority`
* Enable the IRQ with number `tfm_irq_number`
* Define a function with the name `tfm_irq_name`. This function will be put in
  the vector table by the linker (as the handlers in the startup assembly are
  defined as weak symbols). The code generated for this function will forward
  the call to `tfm_irq_handler`

The signature of the IRQ handler in the partition have to be the following:
``` C
void partition_irq_handler(void);
```

--------------

*Copyright (c) 2018, Arm Limited. All rights reserved.*
