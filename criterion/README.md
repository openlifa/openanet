# openanet-criterion

The interface of a criterion ([openanet 5.4](../SPEC.md)): a program that is given a result and conditions, and finds that
they hold, do not, or that it cannot tell. `import openlifa.openanet.criterion;` with
`openlifa.openanet-criterion = "0.1.0"`.

A criterion is a plugin, one file for every system (`openkal.plugin`); its host runs it held to what it is given.
`idl/criterion.gen.cppm` is written by `OPENIDL_UPDATE=1 mcpp build` in this directory, with GCC 16.
