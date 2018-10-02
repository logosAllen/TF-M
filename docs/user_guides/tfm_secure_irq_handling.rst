###################
Secure IRQ handling
###################

The Armv8-M Architecture makes it possible to configure interrupts to target
secure state.

TF-M makes it possible to declare IRQ handler functions in secure partitions,
and assign them to IRQs. If an interrupt occurs, that targets secure state and
has a handler function assigned in a partition, then TF-M calls that handler
function, with the isolation level determined by TFM_LVL define.

By default TF-M sets up interrupts to target NS state. To configure an interrupt
to target secure state and assign a handler to it the manifest of the partition
must be edited.

See the following example:


.. code-block:: yaml

    {
      "name": "...",
      "type": "...",
      "priority": "...",

      ...

      "irqs": [
        {
          "line_num": "5",
          "signal": "DUAL_TIMER"
          "tfm_irq_name": "DUALTIMER_Handler",
          "tfm_irq_priority": 96,
        },
        {
          "line_name": "TFM_IRQ_LINE_TIMER_1",
          "signal": "TIMER_1"
          "tfm_irq_name": "TIMER1_Handler",
          "tfm_irq_priority": 64,
        }
      ],

      ...

    }

To set up a handler in a partition, the ``irqs`` node must be added. A single
secure partition can have handlers registered for multiple IRQs, in this case
the list ``irqs`` has multiple elements in it.

An IRQ handler is defined by the following nodes:

- ``line_num``: The number of the IRQ.
- ``line_name``: The name of the IRQ line. With the name of the IRQ line there
  must be defined a macro in ``tfm_peripherals_def.h`` which is substituted to
  the IRQ line num.
- ``signal`` The name of the signal for this IRQ
- ``tfm_irq_name``: The name of the privileged IRQ handler. This must be the
  same name that is set in the secure startup assembly file for this IRQ.
- ``tfm_irq_priority``: The priority of the IRQ. This number must be in the
  range [0-255] inclusive. Please note that some of the less significant bits of
  this value might be dropped based on the number of priority bits implemented
  in the platform.

.. Note::

    ``signal``, ``tfm_irq_name`` and ``tfm_irq_priority`` are mandatory.
    Specifying the IRQ line is also mandatory, so exactly one of ``line_num``
    and ``line_name`` must be defined.

If an IRQ handler is registered, TF-M will:

- Set the IRQ with number ``line_num`` or ``line_name`` to target secure state
- Set the priority of IRQ with number ``line_num`` or ``line_name`` to
  ``tfm_irq_priority``
- Define a function with the name ``tfm_irq_name``. This function will be put in
  the vector table by the linker (as the handlers in the startup assembly are
  defined as weak symbols). The code generated for this function will forward
  the call to the function with the name manifest['irqs'][idx].signal post-fixed
  with "_isr".

TF-M configures the interrupt lines to be disabled by default. Interrupts for a
service can be enabled by the secure service by calling
``void tfm_enable_irq(psa_signal_t irq_signal)``. The function can be called in
the service init function.

The signature of the IRQ handler in the partition must be the following:

.. code-block:: c

    void partition_irq_handler(void);

--------------

*Copyright (c) 2018-2019, Arm Limited. All rights reserved.*
