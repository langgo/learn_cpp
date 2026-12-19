use std::sync::OnceLock;
fn main(){
    let config=OnceLock::new();
    println!("empty={}",config.get().is_none());
    config.set(String::from("port=7")).unwrap();
    println!("published={}",config.get().unwrap());
    println!("lazy={}",config.get_or_init(||String::from("unused")));
    let returned=config.set(String::from("port=8")).unwrap_err();
    let stored=config.into_inner().unwrap();
    println!("kept={stored}; returned={returned}");
}
