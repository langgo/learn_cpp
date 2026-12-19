use std::sync::OnceLock;
static CONFIG:OnceLock<String>=OnceLock::new();
fn main(){
    println!("value={}",CONFIG.get_or_init(||String::from("ready")));
}
