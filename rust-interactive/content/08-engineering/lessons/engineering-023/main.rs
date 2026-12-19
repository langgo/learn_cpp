macro_rules! twice { ($value:expr) => { $value * 2 }; }
macro_rules! run_statement {
    ($statement:stmt) => {{
        $statement
        println!("statement executed");
    }};
}
fn main() {
    println!("value={}", twice!(3 + 1));
    run_statement!(let _label = "ready");
}
