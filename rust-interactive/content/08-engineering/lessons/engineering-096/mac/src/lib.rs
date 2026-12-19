use proc_macro::{Delimiter, Group, Ident, Literal, Punct, Spacing, Span, TokenStream, TokenTree};
#[proc_macro]
pub fn make_name(input: TokenStream) -> TokenStream {
    let mut tokens = input.into_iter();
    let literal = match (tokens.next(), tokens.next()) {
        (Some(TokenTree::Literal(value)), None) => value,
        _ => return "compile_error!(\"expected one string literal\")".parse().expect("fixed error tokens"),
    };
    let spelling = literal.to_string();
    if !spelling.starts_with('"') && !spelling.starts_with('r') {
        return "compile_error!(\"expected string literal\")".parse().expect("fixed error tokens");
    }
    let args: TokenStream = [TokenTree::Literal(literal),
        TokenTree::Punct(Punct::new(',', Spacing::Alone)),
        TokenTree::Literal(Literal::string("-generated"))].into_iter().collect();
    [TokenTree::Ident(Ident::new("concat", Span::call_site())),
     TokenTree::Punct(Punct::new('!', Spacing::Alone)),
     TokenTree::Group(Group::new(Delimiter::Parenthesis, args))].into_iter().collect()
}
