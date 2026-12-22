(fn_item body: (_) @function.inside) @function.around
(test_item body: (_) @test.inside) @test.around
(struct_item) @class.around
(enum_item) @class.around
(trait_item) @class.around
(service_item) @class.around
(layer_item) @class.around
(impl_item) @class.around
(parameters (_) @parameter.inside @parameter.around)
(line_comment) @comment.inside
(line_comment)+ @comment.around
(doc_comment) @comment.inside
(doc_comment)+ @comment.around
