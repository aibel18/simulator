:: mogrify -format tga -crop 600x500+450+715 *jpg
:: mogrify -format tga -crop 450x330+440+676 *jpg
:: mogrify -format tga -crop 800x520+678+502 -resize 50%% *jpg 
 mogrify -format jpg -crop 800x520+678+502 -path material *jpg 