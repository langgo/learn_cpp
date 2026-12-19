macro_rules! show_literal {
    ($x:literal) => { stringify!($x) };
}
macro_rules! show_expr {
    ($x:expr) => { format!("{}", $x) };
}
fn main() {
    println!("lit={}", show_literal!("hi"));
    println!("lit_num={}", show_literal!(42));
    println!("expr_num={}", show_expr!(2 + 3));
    println!("expr_str={}", show_expr!("hi"));
}
