fn helper() -> i32 { 7 }
fn main() {
    println!("definition={} call_site={}", renamed::answer!(), renamed::call_site!());
}
