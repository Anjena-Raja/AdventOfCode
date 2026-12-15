use std::env;
use std::fs;

fn main()
{
	let args: Vec<String> = env::args().collect();

	if args.len() != 2
	{
		panic!("Must supply one argument of input file.");
	}

	let file_path = &args[1];
	let contents = fs::read_to_string(file_path)
		.expect("Unable to read file.");

	for ch in contents.chars()
	{
		println!("{ch}");
	}

}
