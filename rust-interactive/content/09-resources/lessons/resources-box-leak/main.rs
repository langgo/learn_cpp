fn leak_short<'a>(value:&'a u32)->&'a mut &'a u32 { Box::leak(Box::new(value)) }
fn main(){
    let number=7;
    let view=leak_short(&number);
    println!("value={}",**view);
}
