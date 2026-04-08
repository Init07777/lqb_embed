module top_module(
    input 			clk		,  //4Hz
    input 			reset	,
	output	[7:0]	ss
); 
	// Write your code here
    reg [2:0] cnt = 3'b0;
    reg [3:0] shi ;
    reg [3:0] ge;
    always@(posedge clk)
    begin
        if(reset)
        begin
         	shi<=0;
            ge<=0;
        end
        else if(cnt!=3'b011) //为什么是3呢？因为第四遍执行完后值才刷新，所以要在第四轮就开始处理
            cnt<=cnt+1;
        else
        begin
            cnt<=0;
            if(ge==4'b1001)
            begin
                ge<=0;
                shi<=shi+1;
            end
            else
                ge<=ge+1;
        end
    end
    assign ss = {shi,ge};
endmodule
